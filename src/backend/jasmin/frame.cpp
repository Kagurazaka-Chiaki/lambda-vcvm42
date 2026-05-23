#include "backend/jasmin/frame.hpp"

#include <algorithm>
#include <cassert>
#include <string>

#include "backend/jasmin/jvm.hpp"

namespace evc::backend::jasmin {

    auto Frame::getNewIndex() -> int {
        assert(local_var_index_ < jvm::kMaxLocalVarIndex);
        return local_var_index_++;
    }

    auto Frame::getNewLabel() -> std::string {
        return std::string{jvm::kLabelPrefix} + std::to_string(label_counter_++);
    }

    void Frame::push(int count) {
        assert(count >= 0);
        current_stack_size_ += count;
        assert(current_stack_size_ <= jvm::kMaxOpStack);
        maximum_stack_size_ = std::max(maximum_stack_size_, current_stack_size_);
    }

    void Frame::pop(int count) {
        assert(count >= 0);
        current_stack_size_ -= count;
        assert(current_stack_size_ >= 0);
    }

    auto Frame::maximumStackSize() const -> int {
        return maximum_stack_size_;
    }

    auto Frame::localLimit() const -> int {
        return local_var_index_;
    }

} // namespace evc::backend::jasmin
