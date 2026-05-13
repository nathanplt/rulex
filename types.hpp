#pragma once

#include <expected>
#include <string>
#include <variant>

namespace rulex {

// Aggregates a pack of callables into a single overloaded callable, for use
// with std::visit.
template <class... Ts> struct overload : Ts... {
  using Ts::operator()...;
};
template <class... Ts> overload(Ts...) -> overload<Ts...>;

// Runtime result of evaluating a rule.
using Value = std::variant<double, bool, std::string>;

enum class ErrorKind {
  FieldNotFound,
  TypeMismatch,
  DivisionByZero,
};

struct Error {
  ErrorKind kind;
  std::string detail;

  friend bool operator==(const Error &, const Error &) = default;
};

template <typename T> using Result = std::expected<T, Error>;

} // namespace rulex
