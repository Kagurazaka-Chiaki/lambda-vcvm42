#ifndef EVC_SRC_BACKEND_JASMIN_FRAME_HPP
#define EVC_SRC_BACKEND_JASMIN_FRAME_HPP

#include <string>

namespace evc::backend::jasmin {

    class Frame {
      public:
        [[nodiscard]] auto getNewIndex() -> int;
        [[nodiscard]] auto getNewLabel() -> std::string;

        void push(int count = 1);
        void pop(int count = 1);

        [[nodiscard]] auto maximumStackSize() const -> int;
        [[nodiscard]] auto localLimit() const -> int;

      private:
        int label_counter_      = 0;
        int local_var_index_    = 0;
        int current_stack_size_ = 0;
        int maximum_stack_size_ = 0;
    };

} // namespace evc::backend::jasmin

#endif // EVC_SRC_BACKEND_JASMIN_FRAME_HPP
