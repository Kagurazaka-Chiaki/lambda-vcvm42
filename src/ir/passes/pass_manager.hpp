#ifndef EVC_SRC_IR_PASSES_PASS_MANAGER_HPP
#define EVC_SRC_IR_PASSES_PASS_MANAGER_HPP

#include "ir/nodes/module.hpp"

namespace evc::ir::passes {

    class PassManager {
      public:
        void run(nodes::Module &) const;
    };

} // namespace evc::ir::passes

#endif // EVC_SRC_IR_PASSES_PASS_MANAGER_HPP
