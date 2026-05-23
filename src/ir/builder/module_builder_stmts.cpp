#include <utility>
#include <vector>

#include "ir/builder/module_builder_internal.hpp"

namespace evc::ir::builder::detail {

    void Builder::visitCompoundStmt(CompoundStmt const &compound) {
        for (auto const &local: compound.locals) { local->accept(*this); }
        for (auto const &child: compound.statements) { buildStatement(*child); }
    }

    void Builder::visitIfStmt(IfStmt const &if_stmt) {
        auto const condition  = buildExpression(*if_stmt.condition);
        auto const else_label = label("if_else");
        auto const end_label  = label("if_end");
        emit(irInstruction(InstructionKind::JumpIfFalse, else_label, {}, {}, {condition}));
        buildStatement(*if_stmt.then_branch);
        if (if_stmt.else_branch != nullptr) {
            emit(irInstruction(InstructionKind::Jump, end_label));
            emit(irInstruction(InstructionKind::Label, else_label));
            buildStatement(*if_stmt.else_branch);
            emit(irInstruction(InstructionKind::Label, end_label));
        } else {
            emit(irInstruction(InstructionKind::Label, else_label));
        }
    }

    void Builder::visitWhileStmt(WhileStmt const &while_stmt) {
        auto const start_label = label("while_start");
        auto const end_label   = label("while_end");

        continue_labels_.push_back(start_label);
        break_labels_.push_back(end_label);

        emit(irInstruction(InstructionKind::Label, start_label));
        auto const condition = buildExpression(*while_stmt.condition);
        emit(irInstruction(InstructionKind::JumpIfFalse, end_label, {}, {}, {condition}));
        buildStatement(*while_stmt.body);
        emit(irInstruction(InstructionKind::Jump, start_label));
        emit(irInstruction(InstructionKind::Label, end_label));

        continue_labels_.pop_back();
        break_labels_.pop_back();
    }

    void Builder::visitForStmt(ForStmt const &for_stmt) {
        if (for_stmt.initializer != nullptr) {
            auto const value = buildExpression(*for_stmt.initializer);
            emit(irInstruction(InstructionKind::Expression, {}, {}, typeForValue(value), {value}));
        }

        auto const start_label    = label("for_start");
        auto const continue_label = label("for_continue");
        auto const end_label      = label("for_end");

        continue_labels_.push_back(continue_label);
        break_labels_.push_back(end_label);

        emit(irInstruction(InstructionKind::Label, start_label));
        if (for_stmt.condition != nullptr) {
            auto const condition = buildExpression(*for_stmt.condition);
            emit(irInstruction(InstructionKind::JumpIfFalse, end_label, {}, {}, {condition}));
        }
        buildStatement(*for_stmt.body);
        emit(irInstruction(InstructionKind::Label, continue_label));
        if (for_stmt.increment != nullptr) {
            auto const value = buildExpression(*for_stmt.increment);
            emit(irInstruction(InstructionKind::Expression, {}, {}, typeForValue(value), {value}));
        }
        emit(irInstruction(InstructionKind::Jump, start_label));
        emit(irInstruction(InstructionKind::Label, end_label));

        continue_labels_.pop_back();
        break_labels_.pop_back();
    }

    void Builder::visitBreakStmt(BreakStmt const &) {
        if (!break_labels_.empty()) { emit(irInstruction(InstructionKind::Jump, break_labels_.back())); }
    }

    void Builder::visitContinueStmt(ContinueStmt const &) {
        if (!continue_labels_.empty()) { emit(irInstruction(InstructionKind::Jump, continue_labels_.back())); }
    }

    void Builder::visitReturnStmt(ReturnStmt const &return_stmt) {
        std::vector<std::string> operands;
        if (return_stmt.value != nullptr) {
            if (!isMainFunction() || keepMainReturnValue(*return_stmt.value)) {
                auto const expected =
                    current_function_ == nullptr ? primitiveIrType(ValueType::Error) : current_function_->return_type;
                operands.push_back(buildExpression(*return_stmt.value, expected));
            }
        }
        emit(irInstruction(InstructionKind::Return, {}, {}, {}, std::move(operands)));
    }

    void Builder::visitExpressionStmt(ExpressionStmt const &expression_stmt) {
        if (expression_stmt.expression != nullptr) {
            auto const value = buildExpression(*expression_stmt.expression);
            emit(irInstruction(InstructionKind::Expression, {}, {}, typeForValue(value), {value}));
        }
    }

    void Builder::visitEmptyStmt(EmptyStmt const &) {
    }

    auto Builder::keepMainReturnValue(Expression const &expression) const -> bool {
        class KeepMainReturnVisitor final : public AstVisitor {
          public:
            void visitAssignExpr(AssignExpr const &) override { keep_ = true; }

            void visitCallExpr(CallExpr const &) override { keep_ = true; }

            void visitUnaryExpr(UnaryExpr const &unary) override { unary.operand->accept(*this); }

            void visitBinaryExpr(BinaryExpr const &binary) override {
                binary.left->accept(*this);
                if (!keep_) { binary.right->accept(*this); }
            }

            void visitArrayAccessExpr(ArrayAccessExpr const &access) override { access.index->accept(*this); }

            [[nodiscard]] auto keep() const -> bool { return keep_; }

          private:
            bool keep_ = false;
        };

        KeepMainReturnVisitor visitor;
        expression.accept(visitor);
        return visitor.keep();
    }

} // namespace evc::ir::builder::detail
