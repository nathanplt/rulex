#include "ast.hpp"
#include "evaluate.hpp"
#include "fold.hpp"
#include "pretty_print.hpp"

#include <iostream>

using namespace rulex;

std::string get_result_value(const Value &val) {
  return std::visit(
      overload{[](double n) -> std::string { return std::to_string(n); },
               [](bool n) -> std::string { return n ? "true" : "false"; },
               [](const std::string &n) -> std::string { return n; }},
      val);
}

int main() {
  // clang-format off
  auto get_discount = if_(
    or_(
      and_(
        field("person.is_member"),
        gt(field("person.cart_total"), num(50.0))),
      eq(field("global.holiday"), boolean(true))),
    if_(lt(mul(num(20.0), num(3.3)), field("person.age")),
      if_(eq(div(num(5.5), num(2.0)), num(2.25)),
          num(20.0),
          field("person.special_discount")),
      num(25.0)),
    add(num(2.0), mul(num(0.3), num(10)))
  );
  // clang-format on

  std::cout << "ORIGINAL EXPRESSION:" << '\n';
  std::cout << pretty_print(*get_discount) << '\n' << '\n';

  auto folded_get_discount = fold(std::move(get_discount));

  std::cout << "AFTER FOLDING:" << '\n';
  std::cout << pretty_print(*folded_get_discount) << '\n' << '\n';

  Context ctx;
  ctx.set("person.is_member", true);
  ctx.set("person.cart_total", 20.0);
  ctx.set("global.holiday", true);
  ctx.set("person.age", 13.0);
  ctx.set("person.special_discount", 30.0);

  auto result = evaluate(*folded_get_discount, ctx);
  if (!result) {
    std::cout << "ERROR EVALUATING: " << result.error().detail << '\n';
    return 1;
  }
  std::cout << "RESULT: " << get_result_value(result.value()) << '\n';

  return 0;
}
