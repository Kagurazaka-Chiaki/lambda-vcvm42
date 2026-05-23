#include <filesystem>
#include <fstream>
#include <iostream>
#include <string_view>
#include <vector>

#include "backend/jasmin/jasmin_backend.hpp"
#include "cli/options.hpp"
#include "frontend/parser/parser.hpp"
#include "ir/builder/module_builder.hpp"
#include "ir/passes/pass_manager.hpp"
#include "sema/checker/checker.hpp"
#include "support/source/source_file.hpp"

namespace {

    auto usage() -> std::string_view {
        return "usage: evc [--backend=jasmin|vm] [--help] <file.vc>\n";
    }

    auto jasminOutputPath(std::string const &input_path) -> std::filesystem::path {
        auto output = std::filesystem::path{input_path};
        output.replace_extension(".j");
        return output;
    }

} // namespace

auto main(int argc, char **argv) -> int {
    std::vector<std::string_view> args;
    args.reserve(static_cast<std::size_t>(argc > 0 ? argc - 1 : 0));
    for (int index = 1; index < argc; ++index) {
        args.emplace_back(argv[index]);
    }

    auto const options = evc::cli::parseOptions(args);
    if (options.show_help) {
        std::cout << usage();
        return 0;
    }

    if (options.hasError()) {
        std::cerr << "evc: " << options.error_message << '\n'
                  << usage();
        return 1;
    }

    if (!options.hasInput()) {
        std::cerr << "evc: missing input file\n"
                  << usage();
        return 1;
    }

    if (options.backend == evc::cli::BackendKind::Vm) {
        std::cerr << "evc: VM backend is not implemented yet\n";
        std::cout << "Compilation was unsuccessful.\n";
        return 1;
    }

    evc::support::source::SourceFile source;
    if (!evc::support::source::tryLoadSourceFile(options.input_path, source)) {
        std::cerr << "evc: unable to read source file: " << options.input_path << '\n';
        return 1;
    }

    std::cout << "======= The EVC compiler =======\n\n";
    std::cout << "Pass 1: Lexical and syntactic Analysis\n";

    evc::frontend::parser::Parser const parser;
    auto const                          unit = parser.parse(source);

    std::cout << "Pass 2: Semantic Analysis\n";
    evc::sema::checker::Checker const checker;
    if (!checker.check(unit)) {
        std::cerr << "semantic check failed\n";
        std::cout << "Compilation was unsuccessful.\n";
        return 1;
    }

    std::cout << "Pass 3: Code Generation\n\n";

    evc::ir::builder::ModuleBuilder const builder;
    auto                                  module = builder.build(unit);

    evc::ir::passes::PassManager const pass_manager;
    pass_manager.run(module);

    switch (options.backend) {
        case evc::cli::BackendKind::Jasmin: {
            evc::backend::jasmin::JasminBackend const backend;
            auto const                                output_path = jasminOutputPath(options.input_path);
            std::ofstream                             output{output_path, std::ios::binary};
            if (!output) {
                std::cerr << "evc: unable to write Jasmin output: " << output_path.string() << '\n';
                return 1;
            }
            output << backend.emit(module);
            break;
        }
        case evc::cli::BackendKind::Vm: {
            std::cerr << "evc: VM backend is not implemented yet\n";
            std::cout << "Compilation was unsuccessful.\n";
            return 1;
        }
    }

    std::cout << "Compilation was successful.\n";
    return 0;
}
