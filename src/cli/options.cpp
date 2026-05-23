#include "cli/options.hpp"

namespace evc::cli {

    auto parseOptions(std::vector<std::string_view> const &args) -> Options {
        Options options{};
        for (auto const arg: args) {
            if (arg == "--help" || arg == "-h") {
                options.show_help = true;
            } else if (arg == "--backend=jasmin") {
                options.backend = BackendKind::Jasmin;
            } else if (arg == "--backend=vm") {
                options.backend = BackendKind::Vm;
            } else if (arg.starts_with("--backend=")) {
                options.error_message = "unknown backend: ";
                options.error_message.append(arg.substr(std::string_view{"--backend="}.size()));
                return options;
            } else if (arg.starts_with("-")) {
                options.error_message = "unknown option: ";
                options.error_message.append(arg);
                return options;
            } else if (!options.input_path.empty()) {
                options.error_message = "too many input files";
                return options;
            } else {
                options.input_path = std::string{arg};
            }
        }
        return options;
    }

} // namespace evc::cli
