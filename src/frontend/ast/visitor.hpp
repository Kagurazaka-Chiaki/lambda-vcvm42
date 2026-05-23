#ifndef EVC_SRC_FRONTEND_AST_VISITOR_HPP
#define EVC_SRC_FRONTEND_AST_VISITOR_HPP

namespace evc::frontend::ast {

    struct Program;
    class PrimitiveType;
    class PointerType;
    class ArrayType;
    class ParameterDecl;
    class VariableDecl;
    class FunctionDecl;
    class CompoundStmt;
    class IfStmt;
    class WhileStmt;
    class ForStmt;
    class BreakStmt;
    class ContinueStmt;
    class ReturnStmt;
    class ExpressionStmt;
    class EmptyStmt;
    class UnaryExpr;
    class BinaryExpr;
    class AssignExpr;
    class CallExpr;
    class ArrayAccessExpr;
    class VarExpr;
    class LiteralExpr;
    class ArrayInitExpr;

    class AstVisitor {
      public:
        virtual ~AstVisitor() = default;

        virtual void visitProgram(Program const &) {}

        virtual void visitPrimitiveType(PrimitiveType const &) {}

        virtual void visitPointerType(PointerType const &) {}

        virtual void visitArrayType(ArrayType const &) {}

        virtual void visitParameterDecl(ParameterDecl const &) {}

        virtual void visitVariableDecl(VariableDecl const &) {}

        virtual void visitFunctionDecl(FunctionDecl const &) {}

        virtual void visitCompoundStmt(CompoundStmt const &) {}

        virtual void visitIfStmt(IfStmt const &) {}

        virtual void visitWhileStmt(WhileStmt const &) {}

        virtual void visitForStmt(ForStmt const &) {}

        virtual void visitBreakStmt(BreakStmt const &) {}

        virtual void visitContinueStmt(ContinueStmt const &) {}

        virtual void visitReturnStmt(ReturnStmt const &) {}

        virtual void visitExpressionStmt(ExpressionStmt const &) {}

        virtual void visitEmptyStmt(EmptyStmt const &) {}

        virtual void visitUnaryExpr(UnaryExpr const &) {}

        virtual void visitBinaryExpr(BinaryExpr const &) {}

        virtual void visitAssignExpr(AssignExpr const &) {}

        virtual void visitCallExpr(CallExpr const &) {}

        virtual void visitArrayAccessExpr(ArrayAccessExpr const &) {}

        virtual void visitVarExpr(VarExpr const &) {}

        virtual void visitLiteralExpr(LiteralExpr const &) {}

        virtual void visitArrayInitExpr(ArrayInitExpr const &) {}
    };

} // namespace evc::frontend::ast

#endif // EVC_SRC_FRONTEND_AST_VISITOR_HPP
