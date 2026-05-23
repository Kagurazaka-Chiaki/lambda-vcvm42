#ifndef EVC_SRC_BACKEND_JASMIN_METHOD_EMITTER_HPP
#define EVC_SRC_BACKEND_JASMIN_METHOD_EMITTER_HPP

#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>

#include "backend/jasmin/frame.hpp"
#include "backend/jasmin/jasmin_writer.hpp"
#include "ir/nodes/module.hpp"

namespace evc::backend::jasmin {

    struct EmittedBody {
        std::string text;
        int         maximum_stack = 0;
        int         local_limit   = 0;
    };

    class MethodEmitter {
      public:
        MethodEmitter(ir::nodes::Module const &module, ir::nodes::Function const &function, std::ostringstream &output);

        void               emit();
        [[nodiscard]] auto emitBody(bool append_void_return) -> EmittedBody;

      private:
        ir::nodes::Module const                         &module_;
        ir::nodes::Function const                       &function_;
        std::ostringstream                               body_;
        JasminWriter                                     output_writer_;
        JasminWriter                                     body_writer_;
        Frame                                            frame_;
        std::unordered_map<std::string, int>             slots_;
        std::unordered_map<std::string, ir::nodes::Type> types_;
        std::unordered_map<std::string, ir::nodes::Type> value_types_;
        std::unordered_map<std::string, std::string>     labels_;

        void emitInstruction(ir::nodes::Instruction const &instruction);
        void emitDeclare(ir::nodes::Instruction const &instruction);
        void emitLiteral(ir::nodes::Instruction const &instruction);
        void emitLoad(ir::nodes::Instruction const &instruction);
        void emitStore(ir::nodes::Instruction const &instruction);
        void emitUnary(ir::nodes::Instruction const &instruction);
        void emitBinary(ir::nodes::Instruction const &instruction);
        void emitBranch(ir::nodes::Instruction const &instruction);
        void emitCall(ir::nodes::Instruction const &instruction);
        void emitReturn(ir::nodes::Instruction const &instruction);
        void emitExpression(ir::nodes::Instruction const &instruction);

        [[nodiscard]] auto slotFor(std::string const &name) const -> int;
        [[nodiscard]] auto typeFor(std::string const &name) const -> ir::nodes::Type;
        [[nodiscard]] auto typeForValue(std::string const &name) const -> ir::nodes::Type;
        [[nodiscard]] auto userFunctionDescriptor(std::string const &name) const -> std::string;
        [[nodiscard]] auto methodHeader() const -> std::string;
        [[nodiscard]] auto isJvmMain() const -> bool;
        [[nodiscard]] auto isClassInitializer() const -> bool;
        [[nodiscard]] auto isInstanceMethod() const -> bool;
        [[nodiscard]] auto mappedLabel(std::string key) -> std::string;
        void               trackCall(ir::nodes::Instruction const &instruction, std::string const &descriptor, int receiver_count = 0);
        void               emitNewModuleObject();
        void               emitLoadReceiver();
        void               emitDuplicateInstruction(std::string_view opcode, ir::nodes::Instruction const &instruction);
        void               emitVariableTable(std::string const &start_label, std::string const &end_label);
        void               emitVariableDirective(
            int                slot,
            std::string const &name,
            std::string const &type_descriptor,
            std::string const &start_label,
            std::string const &end_label
        );
        void bindValue(std::string const &name, ir::nodes::Type const &type);
        void emitLocalLoad(ir::nodes::Type const &type, int slot);
        void emitLocalStore(ir::nodes::Type const &type, int slot);

        void emitFloatComparison(ir::nodes::Instruction const &instruction);
        void emitBooleanComparisonResult(std::string_view branch_opcode);
    };

} // namespace evc::backend::jasmin

#endif // EVC_SRC_BACKEND_JASMIN_METHOD_EMITTER_HPP
