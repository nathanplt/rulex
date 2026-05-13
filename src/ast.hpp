#pragma once

#include <memory>
#include <string>
#include <variant>

namespace rulex {

struct Expr;
using ExprPtr = std::unique_ptr<Expr>;

enum class BinaryOp { Add, Sub, Mul, Div, Eq, Ne, Lt, Le, Gt, Ge, And, Or };

enum class UnaryOp { Not };

struct Num {
  double value;
};

struct Bool {
  bool value;
};

struct Str {
  std::string value;
};

struct Field {
  std::string name;
};

struct Binary {
  BinaryOp op;
  ExprPtr lhs;
  ExprPtr rhs;
};

struct Unary {
  UnaryOp op;
  ExprPtr inner;
};

struct IfThenElse {
  ExprPtr cond;
  ExprPtr then_branch;
  ExprPtr else_branch;
};

struct Expr {
  std::variant<Num, Bool, Str, Field, Binary, Unary, IfThenElse> node;
};

ExprPtr num(double v);
ExprPtr boolean(bool v);
ExprPtr string(std::string v);
ExprPtr field(std::string name);
ExprPtr add(ExprPtr lhs, ExprPtr rhs);
ExprPtr sub(ExprPtr lhs, ExprPtr rhs);
ExprPtr mul(ExprPtr lhs, ExprPtr rhs);
ExprPtr div(ExprPtr lhs, ExprPtr rhs);
ExprPtr eq(ExprPtr lhs, ExprPtr rhs);
ExprPtr ne(ExprPtr lhs, ExprPtr rhs);
ExprPtr lt(ExprPtr lhs, ExprPtr rhs);
ExprPtr le(ExprPtr lhs, ExprPtr rhs);
ExprPtr gt(ExprPtr lhs, ExprPtr rhs);
ExprPtr ge(ExprPtr lhs, ExprPtr rhs);
ExprPtr and_(ExprPtr lhs, ExprPtr rhs);
ExprPtr or_(ExprPtr lhs, ExprPtr rhs);
ExprPtr not_(ExprPtr inner);
ExprPtr if_(ExprPtr cond, ExprPtr then_branch, ExprPtr else_branch);

} // namespace rulex
