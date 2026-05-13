#include "evaluate.hpp"

#include <expected>
#include <format>
#include <functional>
#include <utility>
#include <variant>

namespace rulex {

namespace {

template <typename F>
Result<Value> apply_arithmetic_op(F op, const Value &left, const Value &right) {
  auto left_v = std::get_if<double>(&left);
  auto right_v = std::get_if<double>(&right);

  if (!left_v || !right_v) {
    return std::unexpected(Error{ErrorKind::TypeMismatch,
                                 "arithmetic between non-double operands"});
  }

  return op(*left_v, *right_v);
}

template <typename F>
Result<Value> apply_equality_cmp(F cmp, const Value &left, const Value &right) {
  if (std::holds_alternative<double>(left) &&
      std::holds_alternative<double>(right)) {
    return cmp(std::get<double>(left), std::get<double>(right));
  }
  if (std::holds_alternative<bool>(left) &&
      std::holds_alternative<bool>(right)) {
    return cmp(std::get<bool>(left), std::get<bool>(right));
  }
  if (std::holds_alternative<std::string>(left) &&
      std::holds_alternative<std::string>(right)) {
    return cmp(std::get<std::string>(left), std::get<std::string>(right));
  }
  return std::unexpected(
      Error{ErrorKind::TypeMismatch,
            "equality comparison between different type operands"});
}

template <typename F>
Result<Value> apply_ordering_cmp(F cmp, const Value &left, const Value &right) {
  if (std::holds_alternative<double>(left) &&
      std::holds_alternative<double>(right)) {
    return cmp(std::get<double>(left), std::get<double>(right));
  }
  if (std::holds_alternative<std::string>(left) &&
      std::holds_alternative<std::string>(right)) {
    return cmp(std::get<std::string>(left), std::get<std::string>(right));
  }
  return std::unexpected(
      Error{ErrorKind::TypeMismatch,
            "ordering comparison between unsupported operand types"});
}

template <typename F>
Result<Value> apply_logical_op(F op, const Value &left, const Value &right) {
  if (std::holds_alternative<bool>(left) &&
      std::holds_alternative<bool>(right)) {
    return op(std::get<bool>(left), std::get<bool>(right));
  }
  return std::unexpected(
      Error{ErrorKind::TypeMismatch, "logical operation on non-bool operands"});
}

Result<Value> apply_binary_op(BinaryOp op, const Value &left,
                              const Value &right) {
  switch (op) {
  case BinaryOp::Add:
    return apply_arithmetic_op(std::plus<>{}, left, right);

  case BinaryOp::Sub:
    return apply_arithmetic_op(std::minus<>{}, left, right);

  case BinaryOp::Mul:
    return apply_arithmetic_op(std::multiplies<>{}, left, right);

  case BinaryOp::Div: {
    auto div_safe = [](double num, double denom) -> Result<Value> {
      if (denom == 0.0) {
        return std::unexpected(
            Error{ErrorKind::DivisionByZero, "division by zero"});
      }
      return num / denom;
    };
    return apply_arithmetic_op(div_safe, left, right);
  }

  case BinaryOp::Eq:
    return apply_equality_cmp(std::equal_to<>{}, left, right);

  case BinaryOp::Ne:
    return apply_equality_cmp(std::not_equal_to<>{}, left, right);

  case BinaryOp::Lt:
    return apply_ordering_cmp(std::less<>{}, left, right);

  case BinaryOp::Le:
    return apply_ordering_cmp(std::less_equal<>{}, left, right);

  case BinaryOp::Gt:
    return apply_ordering_cmp(std::greater<>{}, left, right);

  case BinaryOp::Ge:
    return apply_ordering_cmp(std::greater_equal<>{}, left, right);

  case BinaryOp::And:
    return apply_logical_op(std::logical_and<>{}, left, right);

  case BinaryOp::Or:
    return apply_logical_op(std::logical_or<>{}, left, right);
  }
  std::unreachable();
}

Result<Value> apply_unary_op(UnaryOp op, const Value &inner) {
  switch (op) {
  case UnaryOp::Not: {
    if (std::holds_alternative<bool>(inner)) {
      return !std::get<bool>(inner);
    }
    return std::unexpected(
        Error{ErrorKind::TypeMismatch, "logical not on a non-bool type"});
  }
  }
  std::unreachable();
}

} // namespace

Result<Value> evaluate(const Expr &e, const Context &ctx) {
  auto v = overload{
      [](const Num &n) -> Result<Value> { return n.value; },

      [](const Bool &n) -> Result<Value> { return n.value; },

      [](const Str &n) -> Result<Value> { return n.value; },

      [&ctx](const Field &n) -> Result<Value> {
        if (auto p = ctx.get(n.name)) {
          return *p;
        }
        return std::unexpected(
            Error{ErrorKind::FieldNotFound,
                  std::format("field {} not found", n.name)});
      },

      [&ctx](const Binary &n) -> Result<Value> {
        auto left = evaluate(*n.lhs, ctx);
        if (!left)
          return std::unexpected(left.error());

        auto right = evaluate(*n.rhs, ctx);
        if (!right)
          return std::unexpected(right.error());

        return apply_binary_op(n.op, left.value(), right.value());
      },

      [&ctx](const Unary &n) -> Result<Value> {
        auto inner = evaluate(*n.inner, ctx);
        if (!inner) {
          return std::unexpected(inner.error());
        }
        return apply_unary_op(n.op, inner.value());
      },

      [&ctx](const IfThenElse &n) -> Result<Value> {
        auto cond = evaluate(*n.cond, ctx);
        if (!cond) {
          return std::unexpected(cond.error());
        }
        if (!std::holds_alternative<bool>(cond.value())) {
          return std::unexpected(
              Error{ErrorKind::TypeMismatch, "if condition not a bool type"});
        }

        bool cond_v = std::get<bool>(cond.value());
        if (cond_v) {
          auto then_branch = evaluate(*n.then_branch, ctx);
          if (!then_branch) {
            return std::unexpected(then_branch.error());
          }
          return then_branch.value();
        }

        auto else_branch = evaluate(*n.else_branch, ctx);
        if (!else_branch) {
          return std::unexpected(else_branch.error());
        }
        return else_branch.value();
      },
  };

  return std::visit(v, e.node);
}

} // namespace rulex
