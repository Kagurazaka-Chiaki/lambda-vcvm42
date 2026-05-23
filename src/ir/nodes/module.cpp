#include "ir/nodes/module.hpp"

namespace evc::ir::nodes {

    auto valueTypeName(ValueType kind) -> std::string_view {
        switch (kind) {
            case ValueType::Int:
                return "int";
            case ValueType::Float:
                return "float";
            case ValueType::Boolean:
                return "boolean";
            case ValueType::Void:
                return "void";
            case ValueType::String:
                return "string";
            case ValueType::Error:
                return "error";
            case ValueType::Pointer:
                return "pointer";
            case ValueType::Array:
                return "array";
        }
        return "error";
    }

    auto instructionKindName(InstructionKind kind) -> std::string_view {
        switch (kind) {
            case InstructionKind::DeclareLocal:
                return "declare_local";
            case InstructionKind::Load:
                return "load";
            case InstructionKind::Store:
                return "store";
            case InstructionKind::Literal:
                return "literal";
            case InstructionKind::Unary:
                return "unary";
            case InstructionKind::Binary:
                return "binary";
            case InstructionKind::LoadReceiver:
                return "load_receiver";
            case InstructionKind::Call:
                return "call";
            case InstructionKind::StoreGlobal:
                return "store_global";
            case InstructionKind::ArrayInit:
                return "array_init";
            case InstructionKind::ArrayAccess:
                return "array_access";
            case InstructionKind::ArrayStore:
                return "array_store";
            case InstructionKind::Duplicate:
                return "duplicate";
            case InstructionKind::DuplicateX2:
                return "duplicate_x2";
            case InstructionKind::IntToFloat:
                return "int_to_float";
            case InstructionKind::Label:
                return "label";
            case InstructionKind::Jump:
                return "jump";
            case InstructionKind::JumpIfFalse:
                return "jump_if_false";
            case InstructionKind::Branch:
                return "branch";
            case InstructionKind::Loop:
                return "loop";
            case InstructionKind::Return:
                return "return";
            case InstructionKind::Expression:
                return "expression";
        }
        return "expression";
    }

} // namespace evc::ir::nodes
