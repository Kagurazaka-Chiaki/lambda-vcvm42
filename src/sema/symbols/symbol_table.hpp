#ifndef EVC_SRC_SEMA_SYMBOLS_SYMBOL_TABLE_HPP
#define EVC_SRC_SEMA_SYMBOLS_SYMBOL_TABLE_HPP

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace evc::sema::symbols {

    class SymbolTable {
      public:
        SymbolTable();

        auto declare(std::string name) -> bool;
        void openScope();
        void closeScope();

        [[nodiscard]] auto contains(std::string_view name) const -> bool;
        [[nodiscard]] auto containsCurrentScope(std::string_view name) const -> bool;
        [[nodiscard]] auto scopeDepth() const -> std::size_t;

      private:
        std::vector<std::unordered_set<std::string>> scopes_;
    };

} // namespace evc::sema::symbols

#endif // EVC_SRC_SEMA_SYMBOLS_SYMBOL_TABLE_HPP
