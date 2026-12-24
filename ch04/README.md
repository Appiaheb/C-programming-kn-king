# C Programming: A Modern Approach (K. N. King): Study Notes

Working through King's book chapter by chapter. Every example typed by hand, every project done.

**Compile command (always):**

```
gcc -Wall -Wextra -Wpedantic -std=c17 -g file.c -o file && ./file
```

`&&` runs the program only if the compile succeeded, so a failed build never runs a stale binary.

**Environment:** macOS 12.7.6 (Intel), Apple clang 14, VS Code, lldb via CodeLLDB.

---

## Progress log

- **Ch 1-2 done.** `printf` can't see declarations and trusts the format string, so a mismatch (`%d` with a `float`) is undefined behavior. Float to int conversion truncates toward zero. A consistent wrong answer (`0.000000`) is easier to miss than a changing one.
- **Ch 3 done.** `%.Nf` rounds for display and does not change the stored value. `i = x;` truncates and does change the stored value.
- **Ch 4 done.** Precedence vs associativity, int `/` and `%`, assignment returns a value, lvalues, prefix vs postfix, evaluation order is unspecified so reading and modifying one variable in one expression is undefined, unused-expression warnings.

---

# Chapter 4 notes: Expressions

## Expressions
- An **expression** produces a value: a constant, a variable, or operators applied to operands.
- Expressions nest. In `a + (b * c)`, the operand `(b * c)` is itself an expression.
- Habit: when reading C, ask "what value does this produce?"

## Arithmetic operators (4.1)
- Unary: `+` `-`. Binary additive: `+` `-`. Multiplicative: `*` `/` `%`.
- Unary `+` does nothing. It only emphasizes that a value is positive.
- `%` needs integer operands. `7.5 % 2` is a compile error.
- int with int gives an int, so `1 / 2` is `0` (it was never 0.5).
- Mixed int and float promotes the int, so `1 / 2.0f` is `0.5`.
- The type of the **first** step decides whether the fraction survives: `7 / 2 * 2.0f` is `6.0`, but `7 / 2.0f * 2` is `7.0`.
- Zero on the right of `/` or `%` is **undefined behavior**.
- C99 and later: `/` truncates toward zero, `%` takes the sign of the **left** operand, and `(a / b) * b + a % b` always equals `a`.
- C89 negative `/` and `%` were **implementation-defined**.

| Term | Meaning |
|---|---|
| Implementation-defined | The platform chooses one reasonable result and must document it |
| Undefined | The language promises nothing at all |

## Precedence and associativity (Table 4.2)

| Level | Operators | Associativity |
|---|---|---|
| 1 | postfix `++` `--` | left |
| 2 | prefix `++` `--`, unary `+` `-` | right |
| 3 | `*` `/` `%` | left |
| 4 | binary `+` `-` | left |
| 5 | `=` `+=` `-=` `*=` `/=` `%=` | right |

- **Precedence** decides between different levels. **Associativity** breaks ties within a level.
- `10 - 4 - 3` is `(10 - 4) - 3`, which is 3. `24 / 4 * 2` is `(24 / 4) * 2`, which is 12.
- To parenthesize a messy expression: wrap the highest-precedence operator and its operands, repeat, and use associativity for ties.
- A `-` with an operand immediately on its left is binary, otherwise it is unary.
- Nobody memorizes about 50 operators. Look them up and use parentheses freely. They also show the reader your intent.

## Assignment (4.2)
- `v = e` evaluates `e`, converts it to `v`'s type, and stores it in `v`.
- Assignment is an **operator**. Its value is `v` after the assignment, so `i = 72.99f` has the value 72, not 72.99.
- **Side effect:** an operator that changes something besides producing a value. `=` changes its left operand.
- `=` is right associative: `i = j = k = 0` means `i = (j = (k = 0))`.
- In a chain, conversion happens at each step: `f = i = 33.3f` leaves `f` at 33.0.
- Embedded assignments like `k = 1 + (j = i);` are legal but usually bad style.
- The left side must be an **lvalue**, an object stored in memory. `12 = i;` and `i + j = 0;` are compile errors.
- Error wording varies by tool. Clang says "expression is not assignable", VS Code says "must be a modifiable lvalue", and older compilers say "invalid lvalue in assignment".

### Compound assignment
- `+=` `-=` `*=` `/=` `%=`. In `v op= e`, the left side is both the input and the destination.
- The right side is treated as one unit: `i *= j + k` means `i = i * (j + k)`.
- `v -= e` means `v = v - e`, never `e - v`.
- They are right associative: `i += j += k` changes `j` first, then `i`, and `k` is only read.
- Typo trap: `i =+ j` means `i = +j`. It compiles, and clang warns about it.

## Increment and decrement (4.3)
- **Prefix** (`++i`, `--i`): the expression's value is the **new** value.
- **Postfix** (`i++`, `i--`): the expression's value is the **old** value, and the variable changes afterward.
- Either way, the variable changes by 1. With `i = 5`: `i++` produces 5, `++i` produces 6, and `i` ends at 6.
- Chained uses like `k = ++i + j++;` are legal but hard to read.

## Evaluation order (4.4)
- Precedence and associativity decide **grouping**, not **order of evaluation**.
- C doesn't define the order in which subexpressions are evaluated.
- Don't read and modify the same variable in one expression. These are **undefined behavior**:
  - `c = (b = a + 2) - (a = 1);`
  - `j = i * i++;`
  - `y = -x * 3 + y++ % 2;`
- Fix: split into separate statements so the order is fixed.
- Clang warns with `unsequenced modification and access to 'a'`.
- Matching output doesn't make code safe. Safe means the language guarantees the result.

## Expression statements (4.5)
- Any expression plus `;` is a statement, and its value is discarded.
- Useful ones have side effects: `i = 1;`, `i--;`, `++i;`.
- `i * j - 1;` and `i + j;` are legal but do nothing. Clang warns `expression result unused`.

---

## Habits
- Predict first, then run, then compare.
- Read every warning and treat it as an error.
- Warnings appear at compile time. Rerunning `./file` never shows them again.
- A failed compile leaves the old binary in place.
- End output with `\n`. Without it, zsh prints a `%` after the output.
- Test your own rules against evidence.

## Bookmarks (not yet studied)
- Why `%f` is a `double` in warnings, and promotion rules (Ch 7, 9).
- Casts like `(int) x` (Ch 7).
- Relational and logical operators (Ch 5).


## Chapter 4 exercises: notes

### Exercise 2: is `(-i)/j` equal to `-(i/j)` for positive `i` and `j`?
- Yes in C99. `/` truncates toward zero, so the fraction is dropped either way and only the sign differs.
- The result is negative when `i >= j`, and zero otherwise (`int` has no negative zero). Checked with `i = 3, j = 5` (`0 0`) and `i = 7, j = 2` (`-3 -3`).
- In C89 the rounding direction wasn't guaranteed for negative operands, so the two could differ.

### Exercises 3 and 4: `/` with 8 and 5
| Expression | C89 | C99 |
|---|---|---|
| `8 / 5` | 1 | 1 |
| `-8 / 5` | -1 or -2 | -1 |
| `8 / -5` | -1 or -2 | -1 |
| `-8 / -5` | 1 or 2 | 1 |

- C89 is fixed only when **both operands are positive**. If either is negative, `/` may round either way. The trigger is the operands' signs, not the sign of the answer (watch out for `-8 / -5`).

### Exercises 5 and 6: `%` with 8 and 5
| Expression | C89 | C99 |
|---|---|---|
| `8 % 5` | 3 | 3 |
| `-8 % 5` | 2 or -3 | -3 |
| `8 % -5` | 3 or -2 | 3 |
| `-8 % -5` | -3 or 2 | -3 |

- Method: take each possible quotient and solve `(a / b) * b + r = a` for `r`.
- C99 keeps one candidate from each set: `%` takes the sign of the **left** operand.

### Lessons
- `-std=c89` changes which rules the compiler checks, not how the CPU divides. My machine truncates toward zero even in C89 mode, so running the code can't show "all possible values". Those answers come from reasoning.
- Implementation-defined behavior is chosen by the platform, so one machine's output doesn't prove what the standard allows.
- In C89 files, use `/* */` comments, because `//` isn't part of C89.