#pragma once

#include "ast.hpp"
#include "types.hpp"

#include <string>
#include <unordered_map>
#include <utility>

namespace rulex {

// Runtime bindings for field() lookups.
class Context {
public:
  void set(std::string name, Value v) {
    values_[std::move(name)] = std::move(v);
  }

  // Returns nullptr if not found, otherwise a pointer to the stored Value.
  const Value *get(const std::string &name) const {
    auto it = values_.find(name);
    return it == values_.end() ? nullptr : &it->second;
  }

private:
  std::unordered_map<std::string, Value> values_;
};

Result<Value> apply_binary_op(BinaryOp op, const Value &left,
                              const Value &right);

Result<Value> apply_unary_op(UnaryOp op, const Value &inner);

Result<Value> evaluate(const Expr &e, const Context &ctx);

} // namespace rulex
