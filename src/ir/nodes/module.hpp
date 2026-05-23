#ifndef EVC_SRC_IR_NODES_MODULE_HPP
#define EVC_SRC_IR_NODES_MODULE_HPP

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace evc::ir::nodes {

    enum class ValueType {
        Int,
        Float,
        Boolean,
        Void,
        String,
        Error,
        Pointer,
        Array,
    };

    struct Type {
        ValueType                  kind = ValueType::Error;
        std::string                element;
        std::optional<std::size_t> array_size;
    };

    struct Value {
        std::string name;
        Type        type;
        bool        has_initializer = false;
    };

    enum class InstructionKind {
        DeclareLocal,
        Load,
        Store,
        Literal,
        Unary,
        Binary,
        LoadReceiver,
        Call,
        StoreGlobal,
        ArrayInit,
        ArrayAccess,
        ArrayStore,
        Duplicate,
        DuplicateX2,
        IntToFloat,
        Label,
        Jump,
        JumpIfFalse,
        Branch,
        Loop,
        Return,
        Expression,
    };

    struct Instruction {
        InstructionKind          kind = InstructionKind::Expression;
        std::string              result;
        std::string              op;
        Type                     type;
        std::vector<std::string> operands;
    };

    struct BasicBlock {
        std::string              name;
        std::vector<Instruction> instructions;
    };

    struct GlobalInitializer {
        std::string              name;
        std::vector<Instruction> instructions;
    };

    struct Function {
        std::string             name;
        Type                    return_type;
        std::vector<Value>      parameters;
        std::vector<Value>      locals;
        std::vector<BasicBlock> blocks;
    };

    struct Module {
        std::string                    name{"main"};
        std::vector<Value>             globals;
        std::vector<Instruction>       global_initializers;
        std::vector<GlobalInitializer> global_initializer_groups;
        std::vector<Function>          functions;
    };

    [[nodiscard]] auto valueTypeName(ValueType kind) -> std::string_view;
    [[nodiscard]] auto instructionKindName(InstructionKind kind) -> std::string_view;

} // namespace evc::ir::nodes

#endif // EVC_SRC_IR_NODES_MODULE_HPP
