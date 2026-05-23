#include <utility>

#include "ir/builder/module_builder_internal.hpp"

namespace evc::ir::builder::detail {

    using evc::ir::nodes::GlobalInitializer;
    using evc::ir::nodes::Value;

    auto Builder::build(Program const &unit) -> Module {
        module_ = Module{
            .name                      = unit.module_name,
            .globals                   = {},
            .global_initializers       = {},
            .global_initializer_groups = {},
            .functions                 = {}
        };
        unit.accept(*this);
        return std::move(module_);
    }

    void Builder::visitProgram(Program const &unit) {
        for (auto const &declaration: unit.declarations) { collectDeclarationSignature(*declaration); }
        for (auto const &declaration: unit.declarations) { declaration->accept(*this); }
    }

    void Builder::visitFunctionDecl(FunctionDecl const &function_decl) {
        auto const return_type                     = convertType(*function_decl.return_type);
        function_return_types_[function_decl.name] = return_type;

        std::vector<Type> parameter_types;
        parameter_types.reserve(function_decl.parameters.size());
        for (auto const &parameter: function_decl.parameters) {
            parameter_types.push_back(convertType(*parameter->type));
        }
        function_parameter_types_[function_decl.name] = parameter_types;

        auto &function = module_.functions.emplace_back(
            Function{
                .name        = function_decl.name,
                .return_type = return_type,
                .parameters  = {},
                .locals      = {},
                .blocks      = {},
            }
        );

        for (auto const &parameter: function_decl.parameters) {
            auto const type = convertType(*parameter->type);
            function.parameters.push_back(Value{.name = parameter->name, .type = type});
        }

        function.blocks.push_back(BasicBlock{.name = "entry", .instructions = {}});

        auto *previous_function = current_function_;
        auto *previous_block    = current_block_;
        auto  previous_locals   = std::move(local_types_);
        current_function_       = &function;
        current_block_          = &function.blocks.front();
        local_types_.clear();

        for (auto const &parameter: function.parameters) { local_types_[parameter.name] = parameter.type; }

        if (function_decl.body != nullptr) { buildStatement(*function_decl.body); }

        current_function_ = previous_function;
        current_block_    = previous_block;
        local_types_      = std::move(previous_locals);
    }

    void Builder::visitParameterDecl(ParameterDecl const &) {
    }

    void Builder::visitVariableDecl(VariableDecl const &variable) {
        auto const type = convertType(*variable.type);
        if (current_function_ == nullptr) {
            module_.globals.push_back(
                Value{.name = variable.name, .type = type, .has_initializer = variable.initializer != nullptr}
            );
            global_types_[variable.name] = type;
            if (variable.initializer != nullptr) {
                auto &initializer = module_.global_initializer_groups.emplace_back(
                    GlobalInitializer{.name = variable.name, .instructions = {}}
                );
                current_global_initializer_  = &initializer.instructions;
                building_global_initializer_ = true;
                if (type.kind == ValueType::Array) {
                    emitArrayInitializer(variable.name, type, *variable.initializer);
                } else {
                    auto const value = buildExpression(*variable.initializer, type);
                    emit(irInstruction(InstructionKind::Store, variable.name, {}, type, {value}));
                }
                building_global_initializer_ = false;
                current_global_initializer_  = nullptr;
            }
            return;
        }

        current_function_->locals.push_back(Value{.name = variable.name, .type = type});
        local_types_[variable.name] = type;
        emit(irInstruction(InstructionKind::DeclareLocal, variable.name, {}, type));
        if (variable.initializer != nullptr) {
            if (type.kind == ValueType::Array) {
                emitArrayInitializer(variable.name, type, *variable.initializer);
                return;
            }
            auto const value = buildExpression(*variable.initializer, type);
            emit(irInstruction(InstructionKind::Store, variable.name, {}, {}, {value}));
        }
    }

    auto Builder::temp() -> std::string {
        return "%t" + std::to_string(next_temp_++);
    }

    auto Builder::label(std::string prefix) -> std::string {
        return std::move(prefix) + "_" + std::to_string(next_label_++);
    }

    void Builder::buildStatement(Statement const &statement) {
        statement.accept(*this);
    }

    auto Builder::buildExpression(Expression const &expression, Type const &expected) -> std::string {
        current_value_.clear();
        current_type_ = primitiveIrType(ValueType::Error);
        expression.accept(*this);
        coerceCurrentValue(expected);
        return current_value_;
    }

    void Builder::bindValue(std::string value, Type type) {
        current_value_               = std::move(value);
        current_type_                = std::move(type);
        value_types_[current_value_] = current_type_;
    }

    auto Builder::isMainFunction() const -> bool {
        return current_function_ != nullptr && current_function_->name == "main";
    }

    void Builder::collectDeclarationSignature(Declaration const &declaration) {
        class SignatureVisitor final : public AstVisitor {
          public:
            explicit SignatureVisitor(Builder &builder)
                : builder_{builder} {}

            void visitVariableDecl(VariableDecl const &variable) override {
                builder_.global_types_[variable.name] = convertType(*variable.type);
            }

            void visitFunctionDecl(FunctionDecl const &function) override {
                builder_.function_return_types_[function.name] = convertType(*function.return_type);
                auto &parameters                               = builder_.function_parameter_types_[function.name];
                parameters.clear();
                parameters.reserve(function.parameters.size());
                for (auto const &parameter: function.parameters) {
                    parameters.push_back(convertType(*parameter->type));
                }
            }

          private:
            Builder &builder_;
        };

        SignatureVisitor visitor{*this};
        declaration.accept(visitor);
    }

    void Builder::emit(Instruction instruction) {
        if (current_block_ != nullptr) {
            current_block_->instructions.push_back(std::move(instruction));
        } else if (building_global_initializer_) {
            module_.global_initializers.push_back(instruction);
            if (current_global_initializer_ != nullptr) {
                current_global_initializer_->push_back(std::move(instruction));
            }
        }
    }

} // namespace evc::ir::builder::detail
