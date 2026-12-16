#include "node_evaluation.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>

namespace vola {
namespace {

std::int32_t precedence(const EvaluationRules& rules, ExpressionOperator operation)
{
    const auto rank = rules.operator_precedence.find(operation);
    return rank != rules.operator_precedence.end() ? rank->second
                                                   : static_cast<std::int32_t>(operation);
}

// FUN_18001eaf0 compares finite differences using an absolute tolerance.
bool approximately_equal(double lhs, double rhs)
{
    return !std::isnan(lhs) && !std::isnan(rhs) && std::abs(lhs - rhs) < 1e-10;
}

// The original integer remainder uses the x64 truncating conversion to int32.
std::int32_t truncate_to_int32(double value)
{
    const double truncated = std::trunc(value);
    constexpr auto minimum = std::numeric_limits<std::int32_t>::min();
    constexpr auto maximum = std::numeric_limits<std::int32_t>::max();
    if (truncated >= minimum && truncated <= maximum) {
        return static_cast<std::int32_t>(truncated);
    }
    return minimum;
}

double apply_operator(ExpressionOperator operation, double lhs, double rhs)
{
    using Op = ExpressionOperator;
    switch (operation) {
    case Op::logical_or:     return lhs != 0 || rhs != 0;
    case Op::logical_and:    return lhs != 0 && rhs != 0;
    case Op::equal:          return approximately_equal(lhs, rhs);
    case Op::not_equal:      return !approximately_equal(lhs, rhs);
    case Op::less_equal:     return lhs <= rhs;
    case Op::less:           return !approximately_equal(lhs, rhs) && lhs < rhs;
    case Op::greater_equal:  return lhs >= rhs;
    case Op::greater:        return !approximately_equal(lhs, rhs) && lhs > rhs;
    case Op::subtract:
    case Op::prefix_minus:   return lhs - rhs;
    case Op::add:            return rhs + lhs;
    case Op::multiply:       return rhs * lhs;
    case Op::divide:         return approximately_equal(rhs, 0) ? 0 : lhs / rhs;
    case Op::remainder: {
        if (approximately_equal(rhs, 0)) {
            return 0;
        }
        const auto dividend = truncate_to_int32(lhs);
        const auto divisor = truncate_to_int32(rhs);
        if (divisor == 0 || (divisor == -1 && dividend == std::numeric_limits<std::int32_t>::min())) {
            throw std::domain_error("invalid integer remainder");
        }
        return dividend % divisor;
    }
    default:
        return 0;
    }
}

}  // namespace

std::uint32_t evaluate_expression(EvaluationContext& context,
                                  const std::vector<ExpressionToken>& tokens,
                                  std::int32_t row_index,
                                  char tracking_flag,
                                  std::string* diagnostics,
                                  double& result,
                                  std::int32_t source_line)
{
    using Op = ExpressionOperator;
    using Reference = std::weak_ptr<EvaluationNode>;

    const auto evaluate_reference = [&](const Reference& reference, double& value) {
        return evaluate_node(context, reference.lock(), row_index, tracking_flag, diagnostics, value);
    };
    const auto read_operand = [&](const ExpressionToken& operand, double& value) -> std::uint32_t {
        if (const auto* number = std::get_if<double>(&operand)) {
            value = *number;
            return 0;
        }
        return evaluate_reference(std::get<Reference>(operand), value);
    };
    const auto report_error = [&](std::int32_t line, std::uint32_t status) {
        detail::append_diagnostic(diagnostics, context.rules.expression_error_text,
                                  context.rules.error_line_separator, line);
        return status;
    };

    if (tokens.empty()) {
        return 0;
    }
    if (tokens.size() == 2) {
        if (const auto* reference = std::get_if<Reference>(&tokens.front())) {
            return evaluate_reference(*reference, result);
        }
    }
    if (tokens.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max())) {
        throw std::length_error("vector too long");
    }

    std::vector<Op> operators;
    std::vector<ExpressionToken> operands;
    operators.reserve(tokens.size());
    operands.reserve(tokens.size());

    for (std::size_t index = 0; index < tokens.size();) {
        const auto& token = tokens[index];
        const auto* operation = std::get_if<Op>(&token);
        if (operation == nullptr && !std::holds_alternative<EndOfExpression>(token)) {
            operands.push_back(token);
            ++index;
            continue;
        }

        if (operation == nullptr) {
            if (operators.empty()) {
                break;
            }
        } else {
            switch (*operation) {
            case Op::ignored:
                ++index;
                continue;
            case Op::open_parenthesis:
                operators.push_back(*operation);
                ++index;
                continue;
            case Op::close_parenthesis:
                if (!operators.empty() && operators.back() == Op::open_parenthesis) {
                    operators.pop_back();
                    ++index;
                    continue;
                }
                break;
            case Op::prefix_minus: {
                ++index;
                if (index == tokens.size()) {
                    return report_error(source_line, 4);
                }
                const auto& next = tokens[index];
                if (std::holds_alternative<Op>(next)) {
                    // The original pushes a zero left operand for a following operator.
                    operands.emplace_back(0.0);
                    operators.push_back(*operation);
                } else if (const auto* number = std::get_if<double>(&next)) {
                    operands.emplace_back(-*number);
                    ++index;
                } else if (const auto* reference = std::get_if<Reference>(&next)) {
                    // The original uses the caller's result as scratch for this reference.
                    if (const auto status = evaluate_reference(*reference, result); status != 0) {
                        return status;
                    }
                    operands.emplace_back(-result);
                    ++index;
                } else {
                    return 2000;
                }
                continue;
            }
            default:
                if (operators.empty() || operators.back() == Op::open_parenthesis ||
                    precedence(context.rules, operators.back()) <
                        precedence(context.rules, *operation)) {
                    operators.push_back(*operation);
                    ++index;
                    continue;
                }
                break;
            }
        }

        // Reduce the top operator, then retry the current token.
        if (operands.empty()) {
            result = 0;
            return 0;
        }
        double rhs = 0;
        if (const auto status = read_operand(operands.back(), rhs); status != 0) {
            return status;
        }
        if (operands.size() == 1 || operators.empty()) {
            return report_error(source_line, 4);
        }
        operands.pop_back();
        double lhs = 0;
        if (const auto status = read_operand(operands.back(), lhs); status != 0) {
            return status;
        }
        operands.back() = apply_operator(operators.back(), lhs, rhs);
        operators.pop_back();
    }

    if (operands.empty()) {
        result = 0;
        return 0;
    }
    if (operands.size() == 1) {
        if (const auto* reference = std::get_if<Reference>(&operands.back())) {
            const auto node = reference->lock();
            if (node && node->kind == NodeKind::expression && node->text != "DRAWNULL") {
                return report_error(node->source_line, 2001);
            }
        }
    }
    return read_operand(operands.back(), result);
}

}  // namespace vola
