#ifndef EVC_SRC_CLI_OPTIONS_HPP
#define EVC_SRC_CLI_OPTIONS_HPP

#include <string>
#include <string_view>
#include <vector>

namespace evc::cli {

    enum class BackendKind {
        Jasmin,
        Vm,
    };

    struct Options {
        BackendKind backend{BackendKind::Jasmin};
        bool        show_help{false};
        std::string input_path;
        std::string error_message;

        [[nodiscard]] auto hasInput() const -> bool {
            return !input_path.empty();
        }

        [[nodiscard]] auto hasError() const -> bool {
            return !error_message.empty();
        }
    };

    [[nodiscard]] auto parseOptions(std::vector<std::string_view> const &args) -> Options;

} // namespace evc::cli

#endif // EVC_SRC_CLI_OPTIONS_HPP
