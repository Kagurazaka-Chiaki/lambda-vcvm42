#include <string>
#include <utility>

#include "ir/builder/module_builder_internal.hpp"

namespace evc::ir::builder::detail {

    namespace {

        class ArrayStoreTargetEmitter final : public AstVisitor {
          public:
            ArrayStoreTargetEmitter(Builder &builder, AssignExpr const &assignment)
                : builder_{builder}
                , assignment_{assignment} {}

            void visitArrayAccessExpr(ArrayAccessExpr const &access) override {
                auto const base      = builder_.buildExpression(*access.base);
                auto const base_type = builder_.typeForValue(base);
                auto const index     = builder_.buildExpression(*access.index);
                auto const type      = builder_.arrayElementType(base_type);
                auto const value     = builder_.buildExpression(*assignment_.value, type);
                builder_.emit(irInstruction(InstructionKind::DuplicateX2, {}, {}, type, {value}));
                builder_.emit(irInstruction(InstructionKind::ArrayStore, {}, {}, type, {base, index, value}));
                builder_.bindValue(value, builder_.typeForValue(value));
            }

          private:
            Builder          &builder_;
            AssignExpr const &assignment_;
        };

        class ArrayInitializerEmitter final : public AstVisitor {
          public:
            ArrayInitializerEmitter(Builder &builder, std::string array_name, Type array_type)
                : builder_{builder}
                , array_name_{std::move(array_name)}
                , array_type_{std::move(array_type)} {}

            void visitArrayInitExpr(ArrayInitExpr const &initializer) override {
                auto const element_type = builder_.arrayElementType(array_type_);
                for (std::size_t index = 0; index < initializer.elements.size(); ++index) {
                    auto const base = builder_.temp();
                    auto const slot = builder_.temp();

                    builder_.emit(irInstruction(InstructionKind::Load, base, {}, array_type_, {array_name_}));
                    builder_.bindValue(base, array_type_);
                    builder_.emit(irInstruction(
                        InstructionKind::Literal,
                        slot,
                        std::to_string(index),
                        primitiveIrType(ValueType::Int)
                    ));
                    builder_.bindValue(slot, primitiveIrType(ValueType::Int));
                    auto const value = builder_.buildExpression(*initializer.elements[index], element_type);
                    builder_.emit(
                        irInstruction(InstructionKind::ArrayStore, {}, {}, element_type, {base, slot, value})
                    );
                }
            }

          private:
            Builder    &builder_;
            std::string array_name_;
            Type        array_type_;
        };

    } // namespace

    void Builder::emitArrayStoreAssignment(AssignExpr const &assignment) {
        ArrayStoreTargetEmitter emitter{*this, assignment};
        assignment.target->accept(emitter);
    }

    void Builder::emitArrayInitializer(
        std::string const &array_name,
        Type const        &array_type,
        Expression const  &initializer
    ) {
        ArrayInitializerEmitter emitter{*this, array_name, array_type};
        initializer.accept(emitter);
    }

} // namespace evc::ir::builder::detail
