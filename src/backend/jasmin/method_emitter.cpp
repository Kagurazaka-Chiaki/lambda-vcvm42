#include "backend/jasmin/method_emitter.hpp"

#include <algorithm>
#include <cassert>
#include <string_view>
#include <utility>

#include "backend/jasmin/descriptor.hpp"
#include "backend/jasmin/jvm.hpp"
#include "backend/jasmin/literal_emitter.hpp"
#include "backend/jasmin/opcode.hpp"
#include "backend/jasmin/runtime_abi.hpp"

namespace evc::backend::jasmin {

    namespace {

        using evc::ir::nodes::Instruction;
        using evc::ir::nodes::InstructionKind;
        using evc::ir::nodes::Type;
        using evc::ir::nodes::ValueType;

        inline constexpr std::string_view kClassInitializerIrFunction = "clinit";
        inline constexpr std::string_view kGeneratedArgvLocal         = "argv";
        inline constexpr std::string_view kGeneratedThisLocal         = "this";
        inline constexpr std::string_view kGeneratedMainObjectLocal   = "vc$";

        inline constexpr std::string_view kSetLimitsComment     = "set limits used by this method";
        inline constexpr std::string_view kArrayInitializerNote = "array initializer";
        inline constexpr std::string_view kLoopNote             = "loop";
        inline constexpr std::string_view kLocalNote            = "local";
        inline constexpr std::string_view kUnaryNote            = "unary";
        inline constexpr std::string_view kCompareNote          = "compare";
        inline constexpr std::string_view kBranchNote           = "branch";

    } // namespace

    MethodEmitter::MethodEmitter(ir::nodes::Module const &module, ir::nodes::Function const &function, std::ostringstream &output)
        : module_{module}, function_{function}, output_writer_{output}, body_writer_{body_} {
        if (isJvmMain()) {
            (void) frame_.getNewIndex();
            (void) frame_.getNewIndex();
        } else if (isInstanceMethod()) {
            (void) frame_.getNewIndex();
        }
        for (auto const &parameter: function_.parameters) {
            slots_[parameter.name] = frame_.getNewIndex();
            types_[parameter.name] = parameter.type;
        }
        for (auto const &local: function_.locals) {
            slots_[local.name] = frame_.getNewIndex();
            types_[local.name] = local.type;
        }
    }

    void MethodEmitter::emit() {
        output_writer_.line(jvm::kMethodStart, ' ', methodHeader());
        auto const emitted = emitBody(true);
        output_writer_.raw(emitted.text);
        output_writer_.blank();
        output_writer_.comment(kSetLimitsComment);
        output_writer_.line(jvm::kLimit, ' ', jvm::kLimitLocals, ' ', std::max(1, emitted.local_limit));
        output_writer_.line(jvm::kLimit, ' ', jvm::kLimitStack, ' ', std::max(1, emitted.maximum_stack));
        output_writer_.line(jvm::kMethodEnd, ' ', jvm::kMethodEndName);
        output_writer_.blank();
    }

    auto MethodEmitter::emitBody(bool append_void_return) -> EmittedBody {
        auto const scope_end_label           = mappedLabel(std::string{"scope_end"});
        bool       main_receiver_initialized = false;
        bool       emitted_variable_table    = false;
        for (auto const &block: function_.blocks) {
            auto const start_label = mappedLabel("block:" + block.name);
            if (!isClassInitializer()) {
                body_writer_.line(start_label, jvm::kLabelSuffix);
            }
            if (!emitted_variable_table) {
                emitVariableTable(start_label, scope_end_label);
                emitted_variable_table = true;
            }
            if (isJvmMain() && !main_receiver_initialized) {
                emitNewModuleObject();
                body_writer_.instruction(jvm::kAStore1);
                frame_.pop();
                main_receiver_initialized = true;
            }
            for (auto const &instruction: block.instructions) {
                emitInstruction(instruction);
            }
        }

        if (append_void_return) {
            body_writer_.line(scope_end_label, jvm::kLabelSuffix);
        }
        if (append_void_return && (function_.return_type.kind == ValueType::Void || isJvmMain())) {
            body_writer_.instruction(jvm::kReturn);
        } else if (append_void_return && function_.return_type.kind != ValueType::Void) {
            body_writer_.instruction(jvm::kNop);
        }

        return EmittedBody{
            .text          = body_.str(),
            .maximum_stack = frame_.maximumStackSize(),
            .local_limit   = frame_.localLimit(),
        };
    }

    void MethodEmitter::emitInstruction(Instruction const &instruction) {
        switch (instruction.kind) {
            case InstructionKind::DeclareLocal:
                emitDeclare(instruction);
                break;
            case InstructionKind::Literal:
                emitLiteral(instruction);
                break;
            case InstructionKind::Load:
                emitLoad(instruction);
                break;
            case InstructionKind::Store:
                emitStore(instruction);
                break;
            case InstructionKind::StoreGlobal: {
                auto const type = instruction.type.kind == ValueType::Error ? typeFor(instruction.result) : instruction.type;
                body_writer_.instruction(jvm::kPutStatic, ' ', jvm::memberReference(module_.name, instruction.result), ' ', descriptor(type));
                frame_.pop();
                break;
            }
            case InstructionKind::Unary:
                emitUnary(instruction);
                break;
            case InstructionKind::Binary:
                emitBinary(instruction);
                break;
            case InstructionKind::LoadReceiver:
                emitLoadReceiver();
                break;
            case InstructionKind::Call:
                emitCall(instruction);
                break;
            case InstructionKind::ArrayInit:
                body_writer_.instructionComment(kArrayInitializerNote, ' ', instruction.result);
                frame_.pop(static_cast<int>(instruction.operands.size()));
                frame_.push();
                bindValue(instruction.result, instruction.type);
                break;
            case InstructionKind::ArrayAccess:
                body_writer_.instruction(arrayLoadOpcode(instruction.type));
                frame_.pop();
                bindValue(instruction.result, instruction.type);
                break;
            case InstructionKind::ArrayStore:
                body_writer_.instruction(arrayStoreOpcode(instruction.type));
                frame_.pop(3);
                break;
            case InstructionKind::Duplicate:
                emitDuplicateInstruction(jvm::kDup, instruction);
                break;
            case InstructionKind::DuplicateX2:
                emitDuplicateInstruction(jvm::kDupX2, instruction);
                break;
            case InstructionKind::IntToFloat:
                body_writer_.instruction(jvm::kI2F);
                bindValue(instruction.result, instruction.type);
                break;
            case InstructionKind::Label:
                body_writer_.line(mappedLabel("ir:" + instruction.result), jvm::kLabelSuffix);
                break;
            case InstructionKind::Jump:
                body_writer_.instruction(jvm::kGoto, ' ', mappedLabel("ir:" + instruction.result));
                break;
            case InstructionKind::JumpIfFalse:
                body_writer_.instruction(jvm::kIfEq, ' ', mappedLabel("ir:" + instruction.result));
                frame_.pop();
                break;
            case InstructionKind::Branch:
                emitBranch(instruction);
                break;
            case InstructionKind::Loop:
                body_writer_.instructionComment(kLoopNote, ' ', instruction.op);
                body_writer_.line(jvm::kLabelPrefix, "_", function_.name, "_loop", jvm::kLabelSuffix);
                break;
            case InstructionKind::Return:
                emitReturn(instruction);
                break;
            case InstructionKind::Expression:
                emitExpression(instruction);
                break;
        }
    }

    void MethodEmitter::emitDeclare(Instruction const &instruction) {
        body_writer_.instructionComment(kLocalNote, ' ', instruction.result);
        if (instruction.type.kind == ValueType::Array) {
            auto const size = instruction.type.array_size.value_or(0U);
            emitIntConstant(static_cast<int>(size), body_writer_);
            frame_.push();
            body_writer_.instruction(jvm::kNewArray, ' ', arrayElementName(instruction.type));
            emitLocalStore(instruction.type, slotFor(instruction.result));
            frame_.pop();
        }
    }

    void MethodEmitter::emitLiteral(Instruction const &instruction) {
        switch (instruction.type.kind) {
            case ValueType::Int:
                if (auto const value = parseIntLiteral(instruction.op)) {
                    emitIntConstant(*value, body_writer_);
                } else {
                    body_writer_.instruction(jvm::kLdc, ' ', instruction.op);
                }
                break;
            case ValueType::Float:
                if (auto const value = parseFloatLiteral(instruction.op)) {
                    emitFloatConstant(*value, instruction.op, body_writer_);
                } else {
                    body_writer_.instruction(jvm::kLdc, ' ', instruction.op);
                }
                break;
            case ValueType::Boolean:
                emitIntConstant(instruction.op == "true" ? 1 : 0, body_writer_);
                break;
            case ValueType::String:
                body_writer_.instruction(jvm::kLdc, ' ', quotedStringLiteral(instruction.op));
                break;
            case ValueType::Void:
            case ValueType::Error:
            case ValueType::Pointer:
            case ValueType::Array:
                body_writer_.instruction(jvm::kLdc, ' ', instruction.op);
                break;
        }
        frame_.push();
        bindValue(instruction.result, instruction.type);
    }

    void MethodEmitter::emitLoad(Instruction const &instruction) {
        if (instruction.operands.empty()) {
            return;
        }
        auto const &name = instruction.operands.front();
        if (slots_.contains(name)) {
            auto const type = typeFor(name);
            emitLocalLoad(type, slotFor(name));
        } else {
            body_writer_.instruction(jvm::kGetStatic, ' ', jvm::memberReference(module_.name, name), ' ', descriptor(typeFor(name)));
        }
        frame_.push();
        bindValue(instruction.result, instruction.type);
    }

    void MethodEmitter::emitStore(Instruction const &instruction) {
        auto const type = typeFor(instruction.result);
        if (slots_.contains(instruction.result)) {
            emitLocalStore(type, slotFor(instruction.result));
            frame_.pop();
        } else if (!instruction.result.empty()) {
            body_writer_.instruction(jvm::kPutStatic, ' ', jvm::memberReference(module_.name, instruction.result), ' ', descriptor(type));
            frame_.pop();
        }
    }

    void MethodEmitter::emitUnary(Instruction const &instruction) {
        if (instruction.op == "-") {
            body_writer_.instruction(instruction.type.kind == ValueType::Float ? jvm::kFNeg : jvm::kINeg);
        } else if (instruction.op == "!") {
            body_writer_.instruction(jvm::kIConst1);
            frame_.push();
            body_writer_.instruction(jvm::kIXor);
            frame_.pop();
        } else {
            body_writer_.instructionComment(kUnaryNote, ' ', instruction.op);
        }
        bindValue(instruction.result, instruction.type);
    }

    void MethodEmitter::emitBinary(Instruction const &instruction) {
        if (instruction.op == "+") {
            body_writer_.instruction(instruction.type.kind == ValueType::Float ? jvm::kFAdd : jvm::kIAdd);
            frame_.pop();
        } else if (instruction.op == "-") {
            body_writer_.instruction(instruction.type.kind == ValueType::Float ? jvm::kFSub : jvm::kISub);
            frame_.pop();
        } else if (instruction.op == "*") {
            body_writer_.instruction(instruction.type.kind == ValueType::Float ? jvm::kFMul : jvm::kIMul);
            frame_.pop();
        } else if (instruction.op == "/") {
            body_writer_.instruction(instruction.type.kind == ValueType::Float ? jvm::kFDiv : jvm::kIDiv);
            frame_.pop();
        } else if (!instruction.operands.empty() && typeForValue(instruction.operands.front()).kind == ValueType::Float) {
            emitFloatComparison(instruction);
        } else if (auto const opcode = compareOpcode(instruction.op); !opcode.empty()) {
            emitBooleanComparisonResult(opcode);
        } else {
            body_writer_.instructionComment(kCompareNote, ' ', instruction.op);
            body_writer_.instruction(jvm::kISub);
            frame_.pop();
        }
        bindValue(instruction.result, instruction.type);
    }

    void MethodEmitter::emitBranch(Instruction const &instruction) {
        if (instruction.op == "if_false") {
            body_writer_.instruction(jvm::kIfEq, ' ', mappedLabel("ir:" + instruction.result));
            frame_.pop();
            return;
        }
        if (instruction.op == "goto") {
            body_writer_.instruction(jvm::kGoto, ' ', mappedLabel("ir:" + instruction.result));
            return;
        }
        if (instruction.op == "label") {
            body_writer_.line(mappedLabel("ir:" + instruction.result), jvm::kLabelSuffix);
            return;
        }
        body_writer_.instructionComment(kBranchNote, ' ', instruction.op);
    }

    void MethodEmitter::emitCall(Instruction const &instruction) {
        if (auto const descriptor = runtime_abi::runtimeMethodDescriptor(instruction.op); !descriptor.empty()) {
            body_writer_.instruction(
                jvm::kInvokeStatic,
                ' ',
                jvm::memberReference(runtime_abi::kRuntimeClass, instruction.op),
                descriptor
            );
            trackCall(instruction, std::string{descriptor});
            bindValue(instruction.result, instruction.type);
            return;
        }

        auto const method_descriptor = userFunctionDescriptor(instruction.op);
        body_writer_.instruction(jvm::kInvokeVirtual, ' ', jvm::memberReference(module_.name, instruction.op), method_descriptor);
        trackCall(instruction, method_descriptor, 1);
        bindValue(instruction.result, instruction.type);
    }

    void MethodEmitter::emitReturn(Instruction const &instruction) {
        if (isJvmMain()) {
            if (!instruction.operands.empty() && function_.return_type.kind != ValueType::Void) {
                body_writer_.instruction(jvm::kPop);
                frame_.pop();
            }
            body_writer_.instruction(jvm::kReturn);
            return;
        }

        body_writer_.instruction(returnOpcode(function_.return_type));
        if (function_.return_type.kind != ValueType::Void) {
            frame_.pop();
        }
    }

    void MethodEmitter::emitExpression(Instruction const &instruction) {
        if (instruction.operands.empty()) {
            return;
        }

        auto const type = instruction.type.kind == ValueType::Error ? typeForValue(instruction.operands.front()) : instruction.type;
        if (type.kind != ValueType::Void && type.kind != ValueType::Error) {
            body_writer_.instruction(jvm::kPop);
            frame_.pop();
        }
    }

    auto MethodEmitter::slotFor(std::string const &name) const -> int {
        auto const iterator = slots_.find(name);
        assert(iterator != slots_.end());
        return iterator->second;
    }

    auto MethodEmitter::typeFor(std::string const &name) const -> Type {
        if (auto const iterator = types_.find(name); iterator != types_.end()) {
            return iterator->second;
        }

        auto const global = std::ranges::find_if(module_.globals, [&](auto const &item) {
            return item.name == name;
        });
        if (global != module_.globals.end()) {
            return global->type;
        }

        return {};
    }

    auto MethodEmitter::typeForValue(std::string const &name) const -> Type {
        if (auto const iterator = value_types_.find(name); iterator != value_types_.end()) {
            return iterator->second;
        }
        return typeFor(name);
    }

    auto MethodEmitter::userFunctionDescriptor(std::string const &name) const -> std::string {
        for (auto const &function: module_.functions) {
            if (function.name == name) {
                return methodDescriptor(function);
            }
        }
        return std::string{jvm::kVoidMethodDescriptor};
    }

    auto MethodEmitter::methodHeader() const -> std::string {
        if (isJvmMain()) {
            return std::string{jvm::kPublicModifier} + " " + std::string{jvm::kStaticModifier} + " " + jvm::methodSignature(jvm::kMainName, jvm::kJvmMainDescriptor);
        }
        return jvm::methodSignature(function_.name, methodDescriptor(function_));
    }

    auto MethodEmitter::isJvmMain() const -> bool {
        return function_.name == jvm::kMainName;
    }

    auto MethodEmitter::isClassInitializer() const -> bool {
        return function_.name == kClassInitializerIrFunction;
    }

    auto MethodEmitter::isInstanceMethod() const -> bool {
        return !isJvmMain() && !isClassInitializer();
    }

    auto MethodEmitter::mappedLabel(std::string key) -> std::string {
        if (auto const iterator = labels_.find(key); iterator != labels_.end()) {
            return iterator->second;
        }
        auto label = frame_.getNewLabel();
        labels_.emplace(std::move(key), label);
        return label;
    }

    void MethodEmitter::trackCall(Instruction const &instruction, std::string const &descriptor, int receiver_count) {
        frame_.pop(static_cast<int>(instruction.operands.size()) + receiver_count);
        if (!descriptor.ends_with(std::string{jvm::kVoidDescriptor})) {
            frame_.push();
        }
    }

    void MethodEmitter::emitNewModuleObject() {
        body_writer_.instruction(jvm::kNew, ' ', module_.name);
        frame_.push();
        body_writer_.instruction(jvm::kDup);
        frame_.push();
        body_writer_.instruction(
            jvm::kInvokeNonVirtual,
            ' ',
            jvm::constructorReference(module_.name)
        );
        frame_.pop();
    }

    void MethodEmitter::emitLoadReceiver() {
        if (isJvmMain()) {
            body_writer_.instruction(jvm::kALoad1);
        } else if (isInstanceMethod()) {
            body_writer_.instruction(jvm::kALoad0);
        } else {
            emitNewModuleObject();
            return;
        }
        frame_.push();
    }

    void MethodEmitter::emitDuplicateInstruction(std::string_view opcode, Instruction const &instruction) {
        body_writer_.instruction(opcode);
        frame_.push();
        if (!instruction.operands.empty()) {
            bindValue(instruction.operands.front(), instruction.type);
        }
    }

    void MethodEmitter::emitVariableTable(std::string const &start_label, std::string const &end_label) {
        if (isClassInitializer()) {
            return;
        }

        if (isJvmMain()) {
            emitVariableDirective(0, std::string{kGeneratedArgvLocal}, std::string{jvm::kJvmArgvDescriptor}, start_label, end_label);
            emitVariableDirective(
                1,
                std::string{kGeneratedMainObjectLocal},
                jvm::classDescriptor(module_.name),
                start_label,
                end_label
            );
        } else if (isInstanceMethod()) {
            emitVariableDirective(
                0,
                std::string{kGeneratedThisLocal},
                jvm::classDescriptor(module_.name),
                start_label,
                end_label
            );
        }

        for (auto const &parameter: function_.parameters) {
            emitVariableDirective(slotFor(parameter.name), parameter.name, descriptor(parameter.type), start_label, end_label);
        }
        for (auto const &local: function_.locals) {
            emitVariableDirective(slotFor(local.name), local.name, descriptor(local.type), start_label, end_label);
        }
    }

    void MethodEmitter::emitVariableDirective(
        int                slot,
        std::string const &name,
        std::string const &type_descriptor,
        std::string const &start_label,
        std::string const &end_label
    ) {
        body_writer_.line(
            jvm::kVar,
            ' ',
            slot,
            ' ',
            jvm::kVarIs,
            ' ',
            name,
            ' ',
            type_descriptor,
            ' ',
            jvm::kVarFrom,
            ' ',
            start_label,
            ' ',
            jvm::kVarTo,
            ' ',
            end_label
        );
    }

    void MethodEmitter::bindValue(std::string const &name, Type const &type) {
        if (!name.empty()) {
            value_types_[name] = type;
        }
    }

    void MethodEmitter::emitLocalLoad(Type const &type, int slot) {
        if (auto const opcode = indexedLoadOpcode(type, slot); !opcode.empty()) {
            body_writer_.instruction(opcode);
            return;
        }
        body_writer_.instruction(loadOpcode(type), ' ', slot);
    }

    void MethodEmitter::emitLocalStore(Type const &type, int slot) {
        if (auto const opcode = indexedStoreOpcode(type, slot); !opcode.empty()) {
            body_writer_.instruction(opcode);
            return;
        }
        body_writer_.instruction(storeOpcode(type), ' ', slot);
    }

    void MethodEmitter::emitFloatComparison(Instruction const &instruction) {
        auto const opcode = floatCompareOpcode(instruction.op);
        if (opcode.empty()) {
            return;
        }
        body_writer_.instruction(jvm::kFCmpG);
        emitBooleanComparisonResult(opcode);
    }

    void MethodEmitter::emitBooleanComparisonResult(std::string_view branch_opcode) {
        auto const true_label = frame_.getNewLabel();
        auto const end_label  = frame_.getNewLabel();
        body_writer_.instruction(branch_opcode, ' ', true_label);
        frame_.pop(2);
        body_writer_.instruction(jvm::kIConst0);
        body_writer_.instruction(jvm::kGoto, ' ', end_label);
        body_writer_.line(true_label, jvm::kLabelSuffix);
        body_writer_.instruction(jvm::kIConst1);
        frame_.push();
        body_writer_.line(end_label, jvm::kLabelSuffix);
    }

} // namespace evc::backend::jasmin
