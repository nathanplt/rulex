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

This similar to Google's CEL, AWS Cedar, Open Policy Agent's Rego, and the targeting languages inside many feature-flag platform: a rule is a pure function from a runtime context to a value. The caller decides what to do with the result (e.g., apply a discount, allow an action, send notification).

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
make test       # build and run the test suite
make example    # build and run examples/simple.cpp
```

Requires a C++23 compiler (Apple Clang 17+, Clang 17+, GCC 14+).

## Examples

Currently, the only example is `examples/simple.cpp` which builds a small discount rule, pretty-prints it, runs the constant-folding pass, then evaluates it against a `Context`:

```
ORIGINAL EXPRESSION:
if ((person.is_member && (person.cart_total > 50)) || (global.holiday == true))
    if ((20 * 3.3) < person.age)
        if ((5.5 / 2) == 2.25)
            20
        else
            person.special_discount
    else
        25
else
    (2 + (0.3 * 10))

AFTER FOLDING:
if ((person.is_member && (person.cart_total > 50)) || (global.holiday == true))
    if (66 < person.age)
        person.special_discount
    else
        25
else
    5
```

Constant arithmetic collapses (`(2 + (0.3 * 10))` -> `5`). When an `if`'s condition is itself constant, the whole `if` collapses to the selected branch. Subtrees that depend on field lookups are left the same.

## Future work

Currently this is only an embedded C++ DSL and an AST evaluator. Eventually I would like to add the following:

- Parser (text or JSON → `Expr`) and serializer (`Expr` → JSON)
- Static type checking - reject `add(num, bool)` before evaluation
- Further optimization passes
- An explanation/trace pass for logs
- Short-circuit semantics for `And` / `Or`
- External context format and parser to build internal `Context` objects
- Build examples, e.g., a checkout decision service showing how Rulex computes discounts, shipping eligibility, tax rates, and fraud scores from one shared context
