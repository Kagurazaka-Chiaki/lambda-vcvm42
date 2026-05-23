#include "sema/symbols/symbol_table.hpp"

#include <algorithm>
#include <utility>

namespace evc::sema::symbols {

    SymbolTable::SymbolTable() : scopes_{std::unordered_set<std::string>{}} {
    }

    auto SymbolTable::declare(std::string name) -> bool {
        if (scopes_.empty()) {
            openScope();
        }
        return scopes_.back().insert(std::move(name)).second;
    }

    void SymbolTable::openScope() {
        scopes_.emplace_back();
    }

    void SymbolTable::closeScope() {
        if (scopes_.size() > 1) {
            scopes_.pop_back();
        }
    }

    auto SymbolTable::contains(std::string_view name) const -> bool {
        return std::ranges::any_of(scopes_.rbegin(), scopes_.rend(), [name](auto const &scope) {
            return scope.contains(std::string{name});
        });
    }

    auto SymbolTable::containsCurrentScope(std::string_view name) const -> bool {
        return !scopes_.empty() && scopes_.back().contains(std::string{name});
    }

    auto SymbolTable::scopeDepth() const -> std::size_t {
        return scopes_.size();
    }

} // namespace evc::sema::symbols
