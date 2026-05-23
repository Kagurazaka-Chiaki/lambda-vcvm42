#ifndef EVC_SRC_SUPPORT_SOURCE_SOURCE_FILE_HPP
#define EVC_SRC_SUPPORT_SOURCE_SOURCE_FILE_HPP

#include <string>
#include <string_view>

namespace evc::support::source {

    struct SourcePosition {
        int line   = 1;
        int column = 1;
    };

    struct SourceSpan {
        SourcePosition start{};
        SourcePosition finish{};
    };

    struct SourceFile {
        std::string path;
        std::string text;
    };

    [[nodiscard]] auto tryLoadSourceFile(std::string const &path, SourceFile &source) -> bool;
    [[nodiscard]] auto formatSourceSpan(SourceSpan const &span) -> std::string;

} // namespace evc::support::source

#endif // EVC_SRC_SUPPORT_SOURCE_SOURCE_FILE_HPP
