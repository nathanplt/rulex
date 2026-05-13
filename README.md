# Rulex

A small embedded decision language in modern C++23. Rules are values you build with factory functions, then evaluate against a runtime context.

```cpp
auto rule = if_(
    and_(gt(field("cart.total"), num(100.0)),
         field("customer.is_member")),
    num(15.0),
    num(5.0));

Context ctx;
ctx.set("cart.total", 150.0);
ctx.set("customer.is_member", true);

auto result = evaluate(*rule, ctx);  // *result == Value{15.0}
```

This is the same shape as Google's CEL, AWS Cedar, Open Policy Agent's Rego, and the targeting languages inside every feature-flag platform: a rule is a pure function from a runtime context to a value. The caller decides what to do with the result - apply a discount, allow an action, set a feature flag, score a transaction.

## Language

| Category    | Constructors                       |
| ----------- | ---------------------------------- |
| Literals    | `num`, `boolean`, `string`         |
| Lookup      | `field("name")`                    |
| Arithmetic  | `add`, `sub`, `mul`, `div`         |
| Comparison  | `eq`, `ne`, `lt`, `le`, `gt`, `ge` |
| Logical     | `and_`, `or_`, `not_`              |
| Conditional | `if_(cond, then, else)`            |

Evaluation returns `std::expected<Value, Error>`. Typed errors: `FieldNotFound`, `TypeMismatch`, `DivisionByZero`.

## Build

```
make test
```

Requires a C++23 compiler (Apple Clang 17+, Clang 17+, GCC 14+).

## Future work

Currently this is only an embedded C++ DSL and an AST evaluator. Eventually I would like to add the following:

- Parser (text or JSON → `Expr`) and serializer (`Expr` → JSON)
- Static type checking — reject `add(num, bool)` before evaluation
- Constant folding and other optimization passes
- An explanation/trace pass for logs
- Short-circuit semantics for `And` / `Or`
- External context format and parser to build internal `Context` objects
- Build examples, e.g., a checkout decision service showing how Rulex computes discounts, shipping eligibility, tax rates, and fraud scores from one shared context
