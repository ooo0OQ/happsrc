#ifndef VOLA_SYMBOL_DISPATCH_HPP
#define VOLA_SYMBOL_DISPATCH_HPP

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_set>

namespace vola {

struct SymbolNode {
    std::string name;
};

struct TableValues;
struct SymbolEnvironment;

class SymbolHandler {
public:
    virtual ~SymbolHandler() = default;

    virtual std::uint32_t evaluate(SymbolEnvironment*& environment,
                                   std::shared_ptr<void>& owner,
                                   std::shared_ptr<SymbolNode>& node,
                                   std::int32_t row_index,
                                   char tracking_flag,
                                   std::string* diagnostics,
                                   double& result) = 0;
};

using SymbolHandlers = std::map<std::string, std::shared_ptr<SymbolHandler>>;

struct Fnv1aStringHash {
    std::size_t operator()(std::string_view name) const noexcept;
};

struct SymbolEnvironment {
    SymbolHandlers local_handlers;
    std::unordered_set<std::string, Fnv1aStringHash> referenced_globals;
    const TableValues* table = nullptr;
};

struct SymbolContext {
    std::weak_ptr<void> owner;
    SymbolEnvironment* environment;
};

// Source-level equivalent of FUN_1800904b0. The caller supplies the global
// registry (DAT_18011ce10) and the handlers for the original virtual call.
// The node and selected handler must be valid. The environment must be valid
// for local lookup and when recording global references.
std::uint32_t evaluate_symbol(SymbolContext& context,
                              const SymbolHandlers& global_handlers,
                              std::shared_ptr<SymbolNode> input_node,
                              std::int32_t row_index,
                              char tracking_flag,
                              std::string* diagnostics,
                              double& result);

namespace detail {
double missing_value() noexcept;
}

}  // namespace vola

#endif
