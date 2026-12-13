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
using ExpressionToken = std::variant<ExpressionOperator, double,
                                     std::weak_ptr<EvaluationNode>, EndOfExpression>;

struct EvaluationNode : SymbolNode {
    NodeKind kind = NodeKind::number;
    double number = 0;
    std::int32_t symbol_id = -1;
    std::int32_t column_index = -1;
    std::int32_t source_line = 0;
    std::string text;
    std::vector<ExpressionToken> tokens;
};

struct TableValues {
    std::size_t column_count = 0;
    std::vector<std::uint64_t> row_keys;
    std::unordered_map<std::uint64_t, std::vector<double>> rows_by_key;
};

struct EvaluationRules {
    // DAT_18011c0e0 overrides the rank of an operator. Absent entries use its code.
    std::unordered_map<ExpressionOperator, std::int32_t> operator_precedence{};
    std::string expression_error_text{};  // DAT_180114608
    std::string error_line_separator = "ErrLine.";
};

struct EvaluationContext {
    SymbolContext symbols;
    const SymbolHandlers& global_handlers;
    std::map<std::int32_t, double> numeric_overrides{};
    EvaluationRules rules{};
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
