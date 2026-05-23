#ifndef EVC_SRC_IR_BUILDER_MODULE_BUILDER_INTERNAL_HPP
#define EVC_SRC_IR_BUILDER_MODULE_BUILDER_INTERNAL_HPP

#include <string>
#include <unordered_map>
#include <vector>

#include "frontend/ast/nodes.hpp"
#include "frontend/ast/program.hpp"
#include "ir/nodes/module.hpp"

namespace evc::ir::builder::detail {

    using evc::frontend::ast::ArrayAccessExpr;
    using evc::frontend::ast::ArrayInitExpr;
    using evc::frontend::ast::ArrayType;
    using evc::frontend::ast::AssignExpr;
    using evc::frontend::ast::AstVisitor;
    using evc::frontend::ast::BinaryExpr;
    using evc::frontend::ast::BreakStmt;
    using evc::frontend::ast::CallExpr;
    using evc::frontend::ast::CompoundStmt;
    using evc::frontend::ast::ContinueStmt;
    using evc::frontend::ast::Declaration;
    using evc::frontend::ast::EmptyStmt;
    using evc::frontend::ast::Expression;
    using evc::frontend::ast::ExpressionStmt;
    using evc::frontend::ast::ForStmt;
    using evc::frontend::ast::FunctionDecl;
    using evc::frontend::ast::IfStmt;
    using evc::frontend::ast::LiteralExpr;
    using evc::frontend::ast::LiteralKind;
    using evc::frontend::ast::ParameterDecl;
    using evc::frontend::ast::PointerType;
    using evc::frontend::ast::PrimitiveType;
    using evc::frontend::ast::PrimitiveTypeKind;
    using evc::frontend::ast::Program;
    using evc::frontend::ast::ReturnStmt;
    using evc::frontend::ast::Statement;
    using evc::frontend::ast::TypeNode;
    using evc::frontend::ast::UnaryExpr;
    using evc::frontend::ast::VarExpr;
    using evc::frontend::ast::VariableDecl;
    using evc::frontend::ast::WhileStmt;
    using evc::ir::nodes::BasicBlock;
    using evc::ir::nodes::Function;
    using evc::ir::nodes::Instruction;
    using evc::ir::nodes::InstructionKind;
    using evc::ir::nodes::Module;
    using evc::ir::nodes::Type;
    using evc::ir::nodes::ValueType;

    [[nodiscard]] auto primitiveIrType(ValueType kind) -> Type;
    [[nodiscard]] auto literalIrType(LiteralKind kind) -> Type;
    [[nodiscard]] auto sameType(Type const &left, Type const &right) -> bool;
    [[nodiscard]] auto isNumeric(Type const &type) -> bool;
    [[nodiscard]] auto shouldCoerceIntToFloat(Type const &from, Type const &to) -> bool;
    [[nodiscard]] auto irInstruction(
        InstructionKind          kind,
        std::string              result   = {},
        std::string              op       = {},
        Type                     type     = {},
        std::vector<std::string> operands = {}
    ) -> Instruction;
    [[nodiscard]] auto convertType(TypeNode const &type) -> Type;

    class Builder final : public AstVisitor {
      public:
        [[nodiscard]] auto build(Program const &unit) -> Module;

        void visitProgram(Program const &unit) override;
        void visitFunctionDecl(FunctionDecl const &function_decl) override;
        void visitParameterDecl(ParameterDecl const &parameter) override;
        void visitVariableDecl(VariableDecl const &variable) override;

        void visitCompoundStmt(CompoundStmt const &compound) override;
        void visitIfStmt(IfStmt const &if_stmt) override;
        void visitWhileStmt(WhileStmt const &while_stmt) override;
        void visitForStmt(ForStmt const &for_stmt) override;
        void visitBreakStmt(BreakStmt const &break_stmt) override;
        void visitContinueStmt(ContinueStmt const &continue_stmt) override;
        void visitReturnStmt(ReturnStmt const &return_stmt) override;
        void visitExpressionStmt(ExpressionStmt const &expression_stmt) override;
        void visitEmptyStmt(EmptyStmt const &empty_stmt) override;

        void visitLiteralExpr(LiteralExpr const &literal) override;
        void visitVarExpr(VarExpr const &variable) override;
        void visitAssignExpr(AssignExpr const &assignment) override;
        void visitUnaryExpr(UnaryExpr const &unary) override;
        void visitBinaryExpr(BinaryExpr const &binary) override;
        void visitCallExpr(CallExpr const &call) override;
        void visitArrayAccessExpr(ArrayAccessExpr const &access) override;
        void visitArrayInitExpr(ArrayInitExpr const &initializer) override;

        [[nodiscard]] auto temp() -> std::string;
        [[nodiscard]] auto label(std::string prefix) -> std::string;
        void               buildStatement(Statement const &statement);
        [[nodiscard]] auto buildExpression(Expression const &expression, Type const &expected = {}) -> std::string;
        void               bindValue(std::string value, Type type);

        [[nodiscard]] auto typeForValue(std::string const &value) const -> Type;
        [[nodiscard]] auto typeForName(std::string const &name) const -> Type;
        [[nodiscard]] auto typeForFunction(std::string const &name) const -> Type;
        [[nodiscard]] auto isBuiltinFunction(std::string const &name) const -> bool;
        [[nodiscard]] auto functionParameterTypes(std::string const &name) const -> std::vector<Type>;
        [[nodiscard]] auto isMainFunction() const -> bool;
        [[nodiscard]] auto keepMainReturnValue(Expression const &expression) const -> bool;
        [[nodiscard]] auto unaryResultType(std::string const &op, Type const &operand) const -> Type;
        [[nodiscard]] auto binaryResultType(std::string const &op, Type const &left, Type const &right) const -> Type;
        [[nodiscard]] auto shouldUseFloatOperands(std::string const &op, Type const &left, Type const &right) const
            -> bool;
        [[nodiscard]] auto arrayElementType(Type const &array_type) const -> Type;
        void               coerceCurrentValue(Type const &expected);
        [[nodiscard]] auto inferExpressionType(Expression const &expression) const -> Type;
        void               collectDeclarationSignature(Declaration const &declaration);
        void               emitShortCircuit(BinaryExpr const &binary);
        void               emitLogicalAnd(BinaryExpr const &binary);
        void               emitLogicalOr(BinaryExpr const &binary);
        void               emitArrayStoreAssignment(AssignExpr const &assignment);
        void emitArrayInitializer(std::string const &array_name, Type const &array_type, Expression const &initializer);
        void emit(Instruction instruction);

        Module                                             module_;
        Function                                          *current_function_           = nullptr;
        BasicBlock                                        *current_block_              = nullptr;
        std::vector<Instruction>                          *current_global_initializer_ = nullptr;
        int                                                next_temp_                  = 0;
        int                                                next_label_                 = 0;
        std::string                                        current_value_;
        Type                                               current_type_{primitiveIrType(ValueType::Error)};
        bool                                               building_global_initializer_ = false;
        std::unordered_map<std::string, Type>              global_types_;
        std::unordered_map<std::string, Type>              local_types_;
        std::unordered_map<std::string, Type>              value_types_;
        std::unordered_map<std::string, Type>              function_return_types_;
        std::unordered_map<std::string, std::vector<Type>> function_parameter_types_;
        std::vector<std::string>                           break_labels_;
        std::vector<std::string>                           continue_labels_;
    };

} // namespace evc::ir::builder::detail

#endif // EVC_SRC_IR_BUILDER_MODULE_BUILDER_INTERNAL_HPP
