#include "support/source/source_file.hpp"

#include <fstream>
#include <iterator>
#include <sstream>
#include <utility>

namespace evc::support::source {

    auto tryLoadSourceFile(std::string const &path, SourceFile &source) -> bool {
        std::ifstream input{path, std::ios::binary};
        if (!input) {
            return false;
        }

        std::string text{std::istreambuf_iterator<char>{input}, std::istreambuf_iterator<char>{}};
        source = {.path = path, .text = std::move(text)};
        return true;
    }

    auto formatSourceSpan(SourceSpan const &span) -> std::string {
        std::ostringstream output;
        output << span.start.line << '(' << span.start.column << ").."
               << span.finish.line << '(' << span.finish.column << ')';
        return output.str();
    }

} // namespace evc::support::source
