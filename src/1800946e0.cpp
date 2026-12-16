#include "node_evaluation.hpp"
#include "msvc_x64_layout.hpp"

#include <cerrno>
#include <cstdlib>
#include <type_traits>
#include <utility>

namespace vola {
namespace {

template <typename Table>
auto find_table_cell(Table& table, std::uint64_t row_index, std::uint64_t column_index)
    -> std::conditional_t<std::is_const_v<Table>, const double*, double*>
{
    if (row_index >= table.row_keys.size() || column_index >= table.column_count) {
        return nullptr;
    }
    const auto row = table.rows_by_key.find(table.row_keys[static_cast<std::size_t>(row_index)]);
    if (row == table.rows_by_key.end() || column_index >= row->second.size()) {
        return nullptr;
    }
    return &row->second[static_cast<std::size_t>(column_index)];
}

// FUN_180016370 reads a cell from the same keyed rows as the writer.
double read_table_value(const TableValues* table, std::int32_t row_index,
                        std::int32_t column_index)
{
    if (table == nullptr || row_index < 0 || column_index < 0) {
        return detail::missing_value();
    }
    const auto* cell = find_table_cell(*table, static_cast<std::uint64_t>(row_index),
                                      static_cast<std::uint64_t>(column_index));
    return cell != nullptr ? *cell : detail::missing_value();
}

}  // namespace

void write_table_value(TableValues& table, std::uint64_t row_index,
                       std::uint64_t column_index, double value)
{
    if (auto* cell = find_table_cell(table, row_index, column_index)) {
        *cell = value;
    }
}

// FUN_18003f990 appends the message, the line separator, and the signed line.
void detail::append_diagnostic(std::string* diagnostics, std::string_view message,
                               std::string_view line_separator, std::int32_t source_line)
{
    if (diagnostics != nullptr) {
        diagnostics->append(message);
        diagnostics->append(line_separator);
        diagnostics->append(std::to_string(source_line));
    }
}

std::uint32_t evaluate_node(EvaluationContext& context,
                            std::shared_ptr<EvaluationNode> input_node,
                            std::int32_t row_index,
                            char tracking_flag,
                            std::string* diagnostics,
                            double& result)
{
    auto node = std::move(input_node);
    if (!node) {
        return 2000;
    }

    switch (node->kind) {
    case NodeKind::symbol:
        return evaluate_symbol(context.symbols, context.global_handlers, node, row_index,
                               tracking_flag, diagnostics, result);
    case NodeKind::data_column: {
        const auto* environment = context.symbols.environment;
        const auto* table = environment != nullptr ? environment->table : nullptr;
        result = read_table_value(table, row_index, node->column_index);
        return 0;
    }
    case NodeKind::number:
        result = node->number;
        return 0;
    case NodeKind::expression:
        break;
    default:
        result = 0;
        return 0;
    }

    if (const auto cached = context.numeric_overrides.find(node->symbol_id);
        cached != context.numeric_overrides.end()) {
        result = cached->second;
        return 0;
    }

    if (!node->text.empty() && node->text.front() == '\'') {
        // FUN_180041130 parses the inner bytes. Its conversion status is discarded.
        const auto length = node->text.size();
        const auto inner = node->text.substr(1, length > 1 ? length - 2 : 0);
        errno = 0;
        result = std::strtod(inner.c_str(), nullptr);
        return 0;
    }

    if (node->tokens.empty()) {
        if (node->text == "DRAWNULL") {
            result = detail::missing_value();
            return 0;
        }
        detail::append_diagnostic(diagnostics, node->text, context.rules.error_line_separator,
                                  node->source_line);
        return 1;
    }

    return evaluate_expression(context, node->tokens, row_index, tracking_flag, diagnostics,
                               result, node->source_line);
}

}  // namespace vola
