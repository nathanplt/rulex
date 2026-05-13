#include "ast.hpp"

#include <memory>
#include <utility>

namespace rulex {

ExprPtr num(double v) { return std::make_unique<Expr>(Num{v}); }

ExprPtr boolean(bool v) { return std::make_unique<Expr>(Bool{v}); }

ExprPtr string(std::string v) {
  return std::make_unique<Expr>(Str{std::move(v)});
}

ExprPtr field(std::string name) {
  return std::make_unique<Expr>(Field{std::move(name)});
}

ExprPtr add(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Add, std::move(lhs), std::move(rhs)});
}

ExprPtr sub(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Sub, std::move(lhs), std::move(rhs)});
}

ExprPtr mul(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Mul, std::move(lhs), std::move(rhs)});
}

ExprPtr div(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Div, std::move(lhs), std::move(rhs)});
}

ExprPtr eq(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Eq, std::move(lhs), std::move(rhs)});
}

ExprPtr ne(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Ne, std::move(lhs), std::move(rhs)});
}

ExprPtr lt(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Lt, std::move(lhs), std::move(rhs)});
}

ExprPtr le(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Le, std::move(lhs), std::move(rhs)});
}

ExprPtr gt(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Gt, std::move(lhs), std::move(rhs)});
}

ExprPtr ge(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Ge, std::move(lhs), std::move(rhs)});
}

ExprPtr and_(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::And, std::move(lhs), std::move(rhs)});
}

ExprPtr or_(ExprPtr lhs, ExprPtr rhs) {
  return std::make_unique<Expr>(
      Binary{BinaryOp::Or, std::move(lhs), std::move(rhs)});
}

ExprPtr not_(ExprPtr inner) {
  return std::make_unique<Expr>(Unary{UnaryOp::Not, std::move(inner)});
}

ExprPtr if_(ExprPtr cond, ExprPtr then_branch, ExprPtr else_branch) {
  return std::make_unique<Expr>(IfThenElse{
      std::move(cond), std::move(then_branch), std::move(else_branch)});
}

} // namespace rulex
