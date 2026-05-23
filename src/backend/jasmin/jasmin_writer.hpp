#ifndef EVC_SRC_BACKEND_JASMIN_JASMIN_WRITER_HPP
#define EVC_SRC_BACKEND_JASMIN_JASMIN_WRITER_HPP

#include <sstream>
#include <string>
#include <string_view>

namespace evc::backend::jasmin {

    class JasminWriter {
      public:
        explicit JasminWriter(std::ostringstream &output) : output_{output} {}

        template<typename... Parts>
        void line(Parts const &...parts) {
            write(parts...);
            output_ << '\n';
        }

        template<typename... Parts>
        void instruction(Parts const &...parts) {
            output_ << kInstructionIndent;
            line(parts...);
        }

        template<typename... Parts>
        void comment(Parts const &...parts) {
            line(kCommentPrefix, parts...);
        }

        template<typename... Parts>
        void instructionComment(Parts const &...parts) {
            instruction(kCommentPrefix, parts...);
        }

        void blank() {
            output_ << '\n';
        }

        void raw(std::string const &text) {
            output_ << text;
        }

      private:
        static constexpr std::string_view kInstructionIndent = "  ";
        static constexpr std::string_view kCommentPrefix     = "; ";

        template<typename Part, typename... Parts>
        void write(Part const &part, Parts const &...parts) {
            output_ << part;
            if constexpr (sizeof...(parts) > 0) {
                write(parts...);
            }
        }

        void write() {}

        std::ostringstream &output_;
    };

} // namespace evc::backend::jasmin

#endif // EVC_SRC_BACKEND_JASMIN_JASMIN_WRITER_HPP
