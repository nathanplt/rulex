#include "ast.hpp"
#include "evaluate.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <string>

using namespace rulex;

static void check_value(const Result<Value> &r, double expected) {
  assert(r.has_value());
  assert(std::holds_alternative<double>(*r));
  assert(std::abs(std::get<double>(*r) - expected) < 1e-9);
}

static void check_value(const Result<Value> &r, bool expected) {
  assert(r.has_value());
  assert(std::holds_alternative<bool>(*r));
  assert(std::get<bool>(*r) == expected);
}

static void check_value(const Result<Value> &r, const std::string &expected) {
  assert(r.has_value());
  assert(std::holds_alternative<std::string>(*r));
  assert(std::get<std::string>(*r) == expected);
}

static void check_error(const Result<Value> &r, ErrorKind kind) {
  assert(!r.has_value());
  assert(r.error().kind == kind);
}

static void test_literals() {
  Context ctx;
  check_value(evaluate(*num(3.0), ctx), 3.0);
  check_value(evaluate(*boolean(true), ctx), true);
  check_value(evaluate(*string("hello"), ctx), std::string{"hello"});
}

static void test_field_lookup() {
  Context ctx;
  ctx.set("cart.total", 42.0);
  ctx.set("customer.is_member", true);
  ctx.set("country", std::string{"US"});

  check_value(evaluate(*field("cart.total"), ctx), 42.0);
  check_value(evaluate(*field("customer.is_member"), ctx), true);
  check_value(evaluate(*field("country"), ctx), std::string{"US"});
}

static void test_field_not_found() {
  Context ctx;
  check_error(evaluate(*field("missing"), ctx), ErrorKind::FieldNotFound);
}

static void test_arithmetic() {
  Context ctx;
  check_value(evaluate(*add(num(2.0), num(3.0)), ctx), 5.0);
  check_value(evaluate(*sub(num(10.0), num(4.0)), ctx), 6.0);
  check_value(evaluate(*mul(num(3.0), num(4.0)), ctx), 12.0);
  check_value(evaluate(*div(num(20.0), num(4.0)), ctx), 5.0);
}

static void test_arithmetic_nested() {
  Context ctx;
  auto e = add(num(3.0), mul(num(4.0), sub(num(10.0), num(2.0))));
  check_value(evaluate(*e, ctx), 35.0);
}

static void test_arithmetic_uses_field() {
  Context ctx;
  ctx.set("cart.total", 250.0);
  auto e = mul(field("cart.total"), num(0.1));
  check_value(evaluate(*e, ctx), 25.0);
}

static void test_division_by_zero() {
  Context ctx;
  check_error(evaluate(*div(num(1.0), num(0.0)), ctx),
              ErrorKind::DivisionByZero);
}

static void test_arithmetic_type_mismatch() {
  Context ctx;
  check_error(evaluate(*add(num(1.0), boolean(true)), ctx),
              ErrorKind::TypeMismatch);
  check_error(evaluate(*mul(string("hi"), num(2.0)), ctx),
              ErrorKind::TypeMismatch);
}

static void test_comparison_numbers() {
  Context ctx;
  check_value(evaluate(*lt(num(1.0), num(2.0)), ctx), true);
  check_value(evaluate(*lt(num(2.0), num(1.0)), ctx), false);
  check_value(evaluate(*le(num(2.0), num(2.0)), ctx), true);
  check_value(evaluate(*gt(num(3.0), num(2.0)), ctx), true);
  check_value(evaluate(*ge(num(2.0), num(2.0)), ctx), true);
  check_value(evaluate(*eq(num(2.0), num(2.0)), ctx), true);
  check_value(evaluate(*ne(num(2.0), num(3.0)), ctx), true);
}

static void test_comparison_strings() {
  Context ctx;
  check_value(evaluate(*eq(string("US"), string("US")), ctx), true);
  check_value(evaluate(*eq(string("US"), string("CA")), ctx), false);
  check_value(evaluate(*ne(string("US"), string("CA")), ctx), true);
}

static void test_comparison_mixed_types_is_error() {
  Context ctx;
  check_error(evaluate(*eq(num(1.0), string("1")), ctx),
              ErrorKind::TypeMismatch);
  check_error(evaluate(*lt(num(1.0), boolean(true)), ctx),
              ErrorKind::TypeMismatch);
}

static void test_logical() {
  Context ctx;
  check_value(evaluate(*and_(boolean(true), boolean(true)), ctx), true);
  check_value(evaluate(*and_(boolean(true), boolean(false)), ctx), false);
  check_value(evaluate(*or_(boolean(false), boolean(true)), ctx), true);
  check_value(evaluate(*or_(boolean(false), boolean(false)), ctx), false);
  check_value(evaluate(*not_(boolean(true)), ctx), false);
  check_value(evaluate(*not_(boolean(false)), ctx), true);
}

static void test_logical_type_mismatch() {
  Context ctx;
  check_error(evaluate(*and_(boolean(true), num(1.0)), ctx),
              ErrorKind::TypeMismatch);
  check_error(evaluate(*not_(num(1.0)), ctx), ErrorKind::TypeMismatch);
}

static void test_if_then_else() {
  Context ctx;
  auto e = if_(boolean(true), num(10.0), num(20.0));
  check_value(evaluate(*e, ctx), 10.0);
  auto e2 = if_(boolean(false), num(10.0), num(20.0));
  check_value(evaluate(*e2, ctx), 20.0);
}

static void test_if_condition_must_be_bool() {
  Context ctx;
  check_error(evaluate(*if_(num(1.0), num(10.0), num(20.0)), ctx),
              ErrorKind::TypeMismatch);
}

static void test_motivating_example() {
  auto rule = if_(and_(gt(field("cart.total"), num(100.0)),
                       field("customer.is_member")),
                  num(15.0), num(5.0));

  Context member_big_cart;
  member_big_cart.set("cart.total", 150.0);
  member_big_cart.set("customer.is_member", true);
  check_value(evaluate(*rule, member_big_cart), 15.0);

  Context nonmember_big_cart;
  nonmember_big_cart.set("cart.total", 150.0);
  nonmember_big_cart.set("customer.is_member", false);
  check_value(evaluate(*rule, nonmember_big_cart), 5.0);

  Context member_small_cart;
  member_small_cart.set("cart.total", 50.0);
  member_small_cart.set("customer.is_member", true);
  check_value(evaluate(*rule, member_small_cart), 5.0);
}

static void test_error_propagates_through_arithmetic() {
  Context ctx;
  auto e = add(num(1.0), field("missing"));
  check_error(evaluate(*e, ctx), ErrorKind::FieldNotFound);
}

static void test_error_propagates_through_if() {
  Context ctx;
  auto e = if_(field("missing"), num(1.0), num(2.0));
  check_error(evaluate(*e, ctx), ErrorKind::FieldNotFound);
}

int main() {
  test_literals();
  test_field_lookup();
  test_field_not_found();
  test_arithmetic();
  test_arithmetic_nested();
  test_arithmetic_uses_field();
  test_division_by_zero();
  test_arithmetic_type_mismatch();
  test_comparison_numbers();
  test_comparison_strings();
  test_comparison_mixed_types_is_error();
  test_logical();
  test_logical_type_mismatch();
  test_if_then_else();
  test_if_condition_must_be_bool();
  test_motivating_example();
  test_error_propagates_through_arithmetic();
  test_error_propagates_through_if();
  std::cout << "all tests passed\n";
  return 0;
}
