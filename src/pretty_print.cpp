#include "pretty_print.hpp"
#include "ast.hpp"
#include "types.hpp"

#include <format>
#include <utility>

namespace rulex {

namespace {

std::string get_op_str(BinaryOp op) {
  switch (op) {
  case BinaryOp::Add:
    return "+";
  case BinaryOp::Sub:
    return "-";
  case BinaryOp::Mul:
    return "*";
  case BinaryOp::Div:
    return "/";
  case BinaryOp::Eq:
    return "==";
  case BinaryOp::Ne:
    return "!=";
  case BinaryOp::Lt:
    return "<";
  case BinaryOp::Le:
    return "<=";
  case BinaryOp::Gt:
    return ">";
  case BinaryOp::Ge:
    return ">=";
  case BinaryOp::And:
    return "&&";
  case BinaryOp::Or:
    return "||";
  }
  std::unreachable();
}

std::string get_op_str(UnaryOp op) {
  switch (op) {
  case UnaryOp::Not:
    return "!";
  }
  std::unreachable();
}

std::string pretty_print_helper(const Expr &e, int depth = 0) {
  auto v = overload{
      [](const Num &n) -> std::string { return std::format("{}", n.value); },

      [](const Bool &n) -> std::string { return std::format("{}", n.value); },

      [](const Str &n) -> std::string {
        return std::format("\"{}\"", n.value);
      },

      [](const Field &n) -> std::string { return n.name; },

      [depth](const Binary &n) -> std::string {
        auto left = pretty_print_helper(*n.lhs, depth);
        auto right = pretty_print_helper(*n.rhs, depth);
        auto op = get_op_str(n.op);
        return std::format("({} {} {})", left, op, right);
      },

      [depth](const Unary &n) -> std::string {
        auto inner = pretty_print_helper(*n.inner, depth);
        auto op = get_op_str(n.op);
        return std::format("{}{}", op, inner);
      },

      [depth](const IfThenElse &n) -> std::string {
        auto cond = pretty_print_helper(*n.cond, depth + 1);
        auto then_branch = pretty_print_helper(*n.then_branch, depth + 1);
        auto else_branch = pretty_print_helper(*n.else_branch, depth + 1);

        auto expr_pad = std::string((depth + 1) * 4, ' ');
        auto else_pad = std::string(depth * 4, ' ');

        return std::format("if {}\n{}{}\n{}else\n{}{}", cond, expr_pad,
                           then_branch, else_pad, expr_pad, else_branch);
      },
  };
  return std::visit(v, e.node);
}

} // namespace

std::string pretty_print(const Expr &e) { return pretty_print_helper(e, 0); }

} // namespace rulex
