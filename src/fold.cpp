#include "fold.hpp"

#include "ast.hpp"
#include "evaluate.hpp"
#include "types.hpp"

#include <expected>
#include <utility>
#include <variant>

namespace rulex {

namespace {

std::optional<Value> get_value(const Expr &e) {
  return std::visit(
      overload{
          [](const Num &n) -> std::optional<Value> { return n.value; },
          [](const Str &n) -> std::optional<Value> { return n.value; },
          [](const Bool &n) -> std::optional<Value> { return n.value; },
          [](const auto &) -> std::optional<Value> { return std::nullopt; }},
      e.node);
}

std::optional<ExprPtr> try_fold_binary_op(BinaryOp op, const Expr &lhs,
                                          const Expr &rhs) {
  auto left_v = get_value(lhs);
  if (!left_v) {
    return std::nullopt;
  }

  auto right_v = get_value(rhs);
  if (!right_v) {
    return std::nullopt;
  }

  auto result = apply_binary_op(op, left_v.value(), right_v.value());
  if (!result) {
    return std::nullopt;
  }

  return std::visit(
      overload{[](double n) { return std::make_unique<Expr>(Num{n}); },
               [](bool n) { return std::make_unique<Expr>(Bool{n}); },
               [](std::string n) {
                 return std::make_unique<Expr>(Str{std::move(n)});
               }},
      result.value());
}

} // namespace

ExprPtr fold(ExprPtr e) {
  auto v = overload{
      [](Num &n) -> ExprPtr { return num(n.value); },

      [](Bool &n) -> ExprPtr { return boolean(n.value); },

      [](Str &n) -> ExprPtr { return string(n.value); },

      [](Field &n) -> ExprPtr { return field(n.name); },

      [](Binary &n) -> ExprPtr {
        auto left = fold(std::move(n.lhs));
        auto right = fold(std::move(n.rhs));

        auto result = try_fold_binary_op(n.op, *left, *right);
        if (!result) {
          return std::make_unique<Expr>(
              Binary{n.op, std::move(left), std::move(right)});
        }
        return std::move(result.value());
      },

      [](Unary &n) {
        auto inner = fold(std::move(n.inner));
        if (n.op == UnaryOp::Not && holds_alternative<Bool>(inner->node)) {
          return boolean(!std::get<Bool>(inner->node).value);
        }
        return std::make_unique<Expr>(Unary{n.op, std::move(inner)});
      },

      [](IfThenElse &n) {
        auto cond = fold(std::move(n.cond));
        auto then_branch = fold(std::move(n.then_branch));
        auto else_branch = fold(std::move(n.else_branch));

        if (std::holds_alternative<Bool>(cond->node)) {
          bool cond_v = std::get<Bool>(cond->node).value;
          if (cond_v) {
            return then_branch;
          }
          return else_branch;
        }

        return if_(std::move(cond), std::move(then_branch),
                   std::move(else_branch));
      },
  };
  return std::visit(v, e->node);
}

} // namespace rulex
