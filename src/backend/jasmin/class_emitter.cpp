#include "backend/jasmin/class_emitter.hpp"

#include <algorithm>
#include <optional>
#include <string>
#include <string_view>

#include "backend/jasmin/descriptor.hpp"
#include "backend/jasmin/frame.hpp"
#include "backend/jasmin/jasmin_writer.hpp"
#include "backend/jasmin/jvm.hpp"
#include "backend/jasmin/literal_emitter.hpp"
#include "backend/jasmin/method_emitter.hpp"

namespace evc::backend::jasmin {

    namespace {

        using evc::ir::nodes::BasicBlock;
        using evc::ir::nodes::Function;
        using evc::ir::nodes::GlobalInitializer;
        using evc::ir::nodes::Instruction;
        using evc::ir::nodes::InstructionKind;
        using evc::ir::nodes::Module;
        using evc::ir::nodes::Type;
        using evc::ir::nodes::Value;
        using evc::ir::nodes::ValueType;

        inline constexpr std::string_view kClassInitializerIrFunction = "clinit";
        inline constexpr std::string_view kSetLimitsComment           = "set limits used by this method";
        inline constexpr std::string_view kStandardClinitNote         = "standard class static initializer ";
        inline constexpr std::string_view kStandardCtorInitNote       = "standard constructor initializer ";

        void emitDefaultGlobalValue(Value const &global, std::string const &module_name, JasminWriter &writer, Frame &frame) {
            if (global.type.kind == ValueType::Array) {
                emitIntConstant(static_cast<int>(global.type.array_size.value_or(0U)), writer);
                frame.push();
                writer.instruction(jvm::kNewArray, ' ', arrayElementName(global.type));
                writer.instruction(jvm::kPutStatic, ' ', jvm::memberReference(module_name, global.name), ' ', descriptor(global.type));
                frame.pop();
                return;
            }

            if (global.type.kind == ValueType::Float) {
                writer.instruction(jvm::kFConst0);
            } else if (global.type.kind == ValueType::String) {
                writer.instruction(jvm::kAConstNull);
            } else {
                writer.instruction(jvm::kIConst0);
            }
            frame.push();
            writer.instruction(jvm::kPutStatic, ' ', jvm::memberReference(module_name, global.name), ' ', descriptor(global.type));
            frame.pop();
        }

        [[nodiscard]] auto globalInitializerFor(Module const &module, std::string const &name) -> GlobalInitializer const * {
            for (auto const &initializer: module.global_initializer_groups) {
                if (initializer.name == name) {
                    return &initializer;
                }
            }
            return nullptr;
        }

        void appendGlobalInitializerInstructions(Module const &module, Function &initializer) {
            for (auto const &global: module.globals) {
                auto const *group = globalInitializerFor(module, global.name);
                if (group == nullptr) {
                    continue;
                }

                if (global.type.kind == ValueType::Array) {
                    initializer.locals.push_back(Value{.name = global.name, .type = global.type, .has_initializer = false});
                    initializer.blocks.front().instructions.push_back(Instruction{
                        .kind     = InstructionKind::DeclareLocal,
                        .result   = global.name,
                        .op       = {},
                        .type     = global.type,
                        .operands = {},
                    });
                }

                initializer.blocks.front().instructions.insert(
                    initializer.blocks.front().instructions.end(),
                    group->instructions.begin(),
                    group->instructions.end()
                );

                if (global.type.kind == ValueType::Array) {
                    initializer.blocks.front().instructions.push_back(Instruction{
                        .kind     = InstructionKind::Load,
                        .result   = {},
                        .op       = {},
                        .type     = global.type,
                        .operands = {global.name},
                    });
                    initializer.blocks.front().instructions.push_back(Instruction{
                        .kind     = InstructionKind::StoreGlobal,
                        .result   = global.name,
                        .op       = {},
                        .type     = global.type,
                        .operands = {global.name},
                    });
                }
            }
        }

    } // namespace

    void emitClassInitializer(Module const &module, std::ostringstream &output) {
        std::ostringstream prefix_body;
        JasminWriter       output_writer{output};
        JasminWriter       prefix_writer{prefix_body};
        Frame              frame;

        for (auto const &global: module.globals) {
            if (!global.has_initializer) {
                emitDefaultGlobalValue(global, module.name, prefix_writer, frame);
            }
        }

        EmittedBody emitted_initializer;
        if (!module.global_initializer_groups.empty()) {
            Function initializer{
                .name        = std::string{kClassInitializerIrFunction},
                .return_type = Type{.kind = ValueType::Void, .element = {}, .array_size = std::nullopt},
                .parameters  = {},
                .locals      = {},
                .blocks      = {BasicBlock{.name = "entry", .instructions = {}}},
            };
            appendGlobalInitializerInstructions(module, initializer);
            emitted_initializer = MethodEmitter{module, initializer, output}.emitBody(false);
        }

        output_writer.comment(kStandardClinitNote);
        output_writer.line(
            jvm::kMethodStart,
            ' ',
            jvm::kStaticModifier,
            ' ',
            jvm::methodSignature(jvm::kClassInitializerName, jvm::kVoidMethodDescriptor)
        );
        output_writer.blank();
        output_writer.raw(prefix_body.str());
        output_writer.raw(emitted_initializer.text);
        output_writer.blank();
        output_writer.comment(kSetLimitsComment);
        output_writer.line(jvm::kLimit, ' ', jvm::kLimitLocals, ' ', std::max(frame.localLimit(), emitted_initializer.local_limit));
        output_writer.line(jvm::kLimit, ' ', jvm::kLimitStack, ' ', std::max(frame.maximumStackSize(), emitted_initializer.maximum_stack));
        output_writer.instruction(jvm::kReturn);
        output_writer.line(jvm::kMethodEnd, ' ', jvm::kMethodEndName);
        output_writer.blank();
    }

    void emitConstructor(std::ostringstream &output) {
        JasminWriter writer{output};
        writer.comment(kStandardCtorInitNote);
        writer.line(
            jvm::kMethodStart,
            ' ',
            jvm::kPublicModifier,
            ' ',
            jvm::methodSignature(jvm::kConstructorName, jvm::kVoidMethodDescriptor)
        );
        writer.line(jvm::kLimit, ' ', jvm::kLimitStack, ' ', 1);
        writer.line(jvm::kLimit, ' ', jvm::kLimitLocals, ' ', 1);
        writer.instruction(jvm::kALoad0);
        writer.instruction(jvm::kInvokeSpecial, ' ', jvm::constructorReference(jvm::kObjectClass));
        writer.instruction(jvm::kReturn);
        writer.line(jvm::kMethodEnd, ' ', jvm::kMethodEndName);
        writer.blank();
    }

} // namespace evc::backend::jasmin
