#include <string>
#include <utility>
#include <vector>

#include "ir/builder/module_builder_internal.hpp"

namespace evc::ir::builder::detail {

    namespace {

        class AssignmentTargetVisitor final : public AstVisitor {
          public:
            [[nodiscard]] static auto inspect(Expression const &expression) -> AssignmentTargetVisitor {
                AssignmentTargetVisitor visitor;
                expression.accept(visitor);
                return visitor;
            }

            void visitVarExpr(VarExpr const &variable) override { name_ = variable.name; }

            void visitArrayAccessExpr(ArrayAccessExpr const &) override { is_array_access_ = true; }

            [[nodiscard]] auto name() const -> std::string const & { return name_; }

            [[nodiscard]] auto isArrayAccess() const -> bool { return is_array_access_; }

          private:
            std::string name_;
            bool        is_array_access_ = false;
        };

    } // namespace

    void Builder::visitLiteralExpr(LiteralExpr const &literal) {
        auto const result = temp();
        auto const type   = literalIrType(literal.literal_kind);
        emit(irInstruction(InstructionKind::Literal, result, literal.value, type));
        bindValue(result, type);
    }

    void Builder::visitVarExpr(VarExpr const &variable) {
        auto const result = temp();
        auto const type   = typeForName(variable.name);
        emit(irInstruction(InstructionKind::Load, result, {}, type, {variable.name}));
        bindValue(result, type);
    }

    void Builder::visitAssignExpr(AssignExpr const &assignment) {
        auto const target = AssignmentTargetVisitor::inspect(*assignment.target);
        if (target.isArrayAccess()) {
            emitArrayStoreAssignment(assignment);
            return;
        }

        auto const target_type = typeForName(target.name());
        auto const value       = buildExpression(*assignment.value, target_type);
        auto const value_type  = typeForValue(value);
        if (!target.name().empty()) {
            emit(irInstruction(InstructionKind::Duplicate, {}, {}, value_type, {value}));
            emit(irInstruction(InstructionKind::Store, target.name(), {}, target_type, {value}));
        }

        bindValue(value, value_type);
    }

    void Builder::visitUnaryExpr(UnaryExpr const &unary) {
        auto const operand = buildExpression(*unary.operand);
        auto const result  = temp();
        auto const type    = unaryResultType(unary.op, typeForValue(operand));
        emit(irInstruction(InstructionKind::Unary, result, unary.op, type, {operand}));
        bindValue(result, type);
    }

    void Builder::visitBinaryExpr(BinaryExpr const &binary) {
        if (binary.op == "&&" || binary.op == "||") {
            emitShortCircuit(binary);
            return;
        }

        auto const left_type_hint  = inferExpressionType(*binary.left);
        auto const right_type_hint = inferExpressionType(*binary.right);
        auto const use_float       = shouldUseFloatOperands(binary.op, left_type_hint, right_type_hint);
        auto const expected        = use_float ? primitiveIrType(ValueType::Float) : primitiveIrType(ValueType::Error);

        auto const left      = buildExpression(*binary.left, expected);
        auto const left_type = typeForValue(left);
        auto const right     = buildExpression(*binary.right, expected);
        auto const result    = temp();
        auto const type      = binaryResultType(binary.op, left_type, typeForValue(right));
        emit(irInstruction(InstructionKind::Binary, result, binary.op, type, {left, right}));
        bindValue(result, type);
    }

    void Builder::visitCallExpr(CallExpr const &call) {
        std::vector<std::string> operands;
        operands.reserve(call.arguments.size());
        if (!isBuiltinFunction(call.callee)) {
            emit(irInstruction(InstructionKind::LoadReceiver, {}, call.callee, primitiveIrType(ValueType::Pointer)));
        }
        auto const parameter_types = functionParameterTypes(call.callee);
        for (std::size_t index = 0; index < call.arguments.size(); ++index) {
            auto const expected =
                index < parameter_types.size() ? parameter_types[index] : primitiveIrType(ValueType::Error);
            operands.push_back(buildExpression(*call.arguments[index], expected));
        }
        auto const result = temp();
        auto const type   = typeForFunction(call.callee);
        emit(irInstruction(InstructionKind::Call, result, call.callee, type, std::move(operands)));
        bindValue(result, type);
    }

    void Builder::visitArrayAccessExpr(ArrayAccessExpr const &access) {
        auto const base   = buildExpression(*access.base);
        auto const type   = arrayElementType(typeForValue(base));
        auto const index  = buildExpression(*access.index);
        auto const result = temp();
        emit(irInstruction(InstructionKind::ArrayAccess, result, {}, type, {base, index}));
        bindValue(result, type);
    }

    void Builder::visitArrayInitExpr(ArrayInitExpr const &initializer) {
        std::vector<std::string> operands;
        operands.reserve(initializer.elements.size());
        for (auto const &element: initializer.elements) { operands.push_back(buildExpression(*element)); }
        auto const result = temp();
        emit(irInstruction(InstructionKind::ArrayInit, result, {}, {}, std::move(operands)));
        bindValue(result, primitiveIrType(ValueType::Array));
    }

    auto Builder::inferExpressionType(Expression const &expression) const -> Type {
        class ExpressionTypeVisitor final : public AstVisitor {
          public:
            explicit ExpressionTypeVisitor(Builder const &builder)
                : builder_{builder} {}

            void visitLiteralExpr(LiteralExpr const &literal) override {
                result_ = literalIrType(literal.literal_kind);
            }

            void visitVarExpr(VarExpr const &variable) override { result_ = builder_.typeForName(variable.name); }

            void visitAssignExpr(AssignExpr const &assignment) override {
                result_ = builder_.inferExpressionType(*assignment.target);
            }

            void visitUnaryExpr(UnaryExpr const &unary) override {
                result_ = builder_.unaryResultType(unary.op, builder_.inferExpressionType(*unary.operand));
            }

            void visitBinaryExpr(BinaryExpr const &binary) override {
                result_ = builder_.binaryResultType(
                    binary.op,
                    builder_.inferExpressionType(*binary.left),
                    builder_.inferExpressionType(*binary.right)
                );
            }

            void visitCallExpr(CallExpr const &call) override { result_ = builder_.typeForFunction(call.callee); }

            void visitArrayAccessExpr(ArrayAccessExpr const &access) override {
                result_ = builder_.arrayElementType(builder_.inferExpressionType(*access.base));
            }

            void visitArrayInitExpr(ArrayInitExpr const &) override { result_ = primitiveIrType(ValueType::Array); }

            [[nodiscard]] auto result() const -> Type { return result_; }

          private:
            Builder const &builder_;
            Type           result_{primitiveIrType(ValueType::Error)};
        };

        ExpressionTypeVisitor visitor{*this};
        expression.accept(visitor);
        return visitor.result();
    }

    void Builder::emitShortCircuit(BinaryExpr const &binary) {
        if (binary.op == "&&") {
            emitLogicalAnd(binary);
            return;
        }
        emitLogicalOr(binary);
    }

    void Builder::emitLogicalAnd(BinaryExpr const &binary) {
        auto const result      = temp();
        auto const false_label = label("and_false");
        auto const end_label   = label("and_end");
        auto const bool_type   = primitiveIrType(ValueType::Boolean);

        auto const left = buildExpression(*binary.left);
        emit(irInstruction(InstructionKind::JumpIfFalse, false_label, {}, {}, {left}));

        auto const right = buildExpression(*binary.right);
        emit(irInstruction(InstructionKind::JumpIfFalse, false_label, {}, {}, {right}));

        emit(irInstruction(InstructionKind::Literal, result, "true", bool_type));
        emit(irInstruction(InstructionKind::Jump, end_label));
        emit(irInstruction(InstructionKind::Label, false_label));
        emit(irInstruction(InstructionKind::Literal, result, "false", bool_type));
        emit(irInstruction(InstructionKind::Label, end_label));
        bindValue(result, bool_type);
    }

    void Builder::emitLogicalOr(BinaryExpr const &binary) {
        auto const result      = temp();
        auto const eval_right  = label("or_right");
        auto const false_label = label("or_false");
        auto const end_label   = label("or_end");
        auto const bool_type   = primitiveIrType(ValueType::Boolean);

        auto const left = buildExpression(*binary.left);
        emit(irInstruction(InstructionKind::JumpIfFalse, eval_right, {}, {}, {left}));
        emit(irInstruction(InstructionKind::Literal, result, "true", bool_type));
        emit(irInstruction(InstructionKind::Jump, end_label));

        emit(irInstruction(InstructionKind::Label, eval_right));
        auto const right = buildExpression(*binary.right);
        emit(irInstruction(InstructionKind::JumpIfFalse, false_label, {}, {}, {right}));
        emit(irInstruction(InstructionKind::Literal, result, "true", bool_type));
        emit(irInstruction(InstructionKind::Jump, end_label));

        emit(irInstruction(InstructionKind::Label, false_label));
        emit(irInstruction(InstructionKind::Literal, result, "false", bool_type));
        emit(irInstruction(InstructionKind::Label, end_label));
        bindValue(result, bool_type);
    }

} // namespace evc::ir::builder::detail
