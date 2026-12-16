#ifndef VOLA_NODE_EVALUATION_HPP
#define VOLA_NODE_EVALUATION_HPP

#include "symbol_dispatch.hpp"

#include <unordered_map>
#include <variant>
#include <vector>

namespace vola {

enum class NodeKind : std::uint8_t {
    symbol = 0,
    expression = 1,
    data_column = 2,
    number = 3,
};

enum class ExpressionOperator : std::int32_t {
    logical_or = 15,
    logical_and = 20,
    equal = 25,
    not_equal = 30,
    less_equal = 35,
    less = 40,
    greater_equal = 45,
    greater = 50,
    subtract = 60,
    add = 65,
    remainder = 70,
    multiply = 75,
    divide = 80,
    ignored = 89,
    prefix_minus = 90,
    close_parenthesis = 95,
    open_parenthesis = 100,
};

struct EvaluationNode;
struct EndOfExpression {};
// Referenced nodes are owned by the caller or the surrounding parse tree.
// The DLL token layout is msvc_x64::ExpressionToken in msvc_x64_layout.hpp.
using ExpressionToken = std::variant<ExpressionOperator, double,
                                     std::weak_ptr<EvaluationNode>, EndOfExpression>;

// Source-level model. The byte offsets refer to msvc_x64::EvaluationNode.
struct EvaluationNode : SymbolNode {
    NodeKind kind = NodeKind::number;      // +0x20
    double number = 0;                     // +0x18
    std::int32_t symbol_id = -1;           // +0xc8
    std::int32_t column_index = -1;        // +0xcc
    std::int32_t source_line = 0;           // +0x11c
    std::string text;                      // +0xa8
    std::vector<ExpressionToken> tokens;   // +0x58
};

// Source-level model. The byte offsets refer to msvc_x64::TableValues.
struct TableValues {
    std::size_t column_count = 0;  // Derived from the column ID vector at +0x28
    std::vector<std::uint64_t> row_keys;                                // +0x10
    std::unordered_map<std::uint64_t, std::vector<double>> rows_by_key;  // +0x40
};

// FUN_180016480 writes an existing cell. Out-of-range and missing cells are ignored.
void write_table_value(TableValues& table, std::uint64_t row_index,
                       std::uint64_t column_index, double value);

// Caller-supplied values for DLL globals. These have no context offsets.
struct EvaluationRules {
    // DAT_18011c0e0 overrides the rank of an operator. Absent entries use its code.
    std::unordered_map<ExpressionOperator, std::int32_t> operator_precedence{};
    std::string expression_error_text{};  // DAT_180114608
    std::string error_line_separator = "ErrLine.";
};

// Source-level model. The DLL context layout is in msvc_x64_layout.hpp.
struct EvaluationContext {
    SymbolContext symbols;                            // DLL fields at +0x00 and +0x10
    const SymbolHandlers& global_handlers;            // DAT_18011ce10
    std::map<std::int32_t, double> numeric_overrides{}; // DLL map at +0x40
    EvaluationRules rules{};                         // DLL globals
};

// FUN_1800946e0 evaluates a parsed node and returns the original status code.
std::uint32_t evaluate_node(EvaluationContext& context,
                            std::shared_ptr<EvaluationNode> input_node,
                            std::int32_t row_index,
                            char tracking_flag,
                            std::string* diagnostics,
                            double& result);

// FUN_18008eae0 evaluates the parser's token sequence, including its end token.
std::uint32_t evaluate_expression(EvaluationContext& context,
                                  const std::vector<ExpressionToken>& tokens,
                                  std::int32_t row_index,
                                  char tracking_flag,
                                  std::string* diagnostics,
                                  double& result,
                                  std::int32_t source_line);

namespace detail {
void append_diagnostic(std::string* diagnostics, std::string_view message,
                       std::string_view line_separator, std::int32_t source_line);
}

}  // namespace vola

#endif
