#include "symbol_dispatch.hpp"

#include <cstring>
#include <limits>
#include <utility>

namespace vola {

double detail::missing_value() noexcept
{
    constexpr std::uint64_t bits = 0x7ff8000000000000ULL;
    static_assert(std::numeric_limits<double>::is_iec559 && sizeof(double) == sizeof(bits));
    double value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// FUN_180097330 hashes the complete name, including any embedded zero bytes.
std::size_t Fnv1aStringHash::operator()(std::string_view name) const noexcept
{
    std::uint64_t hash = 0xcbf29ce484222325ULL;
    for (const char byte : name) {
        hash ^= static_cast<unsigned char>(byte);
        hash *= 0x100000001b3ULL;
    }
    return static_cast<std::size_t>(hash);
}

std::uint32_t evaluate_symbol(SymbolContext& context,
                              const SymbolHandlers& global_handlers,
                              std::shared_ptr<SymbolNode> input_node,
                              std::int32_t row_index,
                              char tracking_flag,
                              std::string* diagnostics,
                              double& result)
{
    // Declare the node first so the temporary owner is released before it.
    auto node = std::move(input_node);
    const auto& name = node->name;
    SymbolHandler* handler;

    if (global_handlers.find(name) != global_handlers.end()) {
        if (tracking_flag != '\0') {
            context.environment->referenced_globals.insert(name);
        }
        // The original performs a checked lookup after recording the name.
        handler = global_handlers.at(name).get();
    } else {
        auto& local_handlers = context.environment->local_handlers;
        if (local_handlers.find(name) == local_handlers.end()) {
            result = detail::missing_value();
            return 0;
        }

        // The original checks membership before accessing the local map with [].
        handler = local_handlers[name].get();
    }

    // Constructing from the weak pointer both acquires ownership and preserves
    // the original std::bad_weak_ptr exception for an expired owner.
    std::shared_ptr<void> owner(context.owner);
    return handler->evaluate(context.environment, owner, node, row_index,
                             tracking_flag, diagnostics, result);
}

}  // namespace vola
