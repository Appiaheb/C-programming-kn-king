# Chapter 6 notes: Loops

**Study Dates:** Thursday, December 31, 2026 – Friday, January 1, 2027  
**Scope Covered:** Sections 6.1–6.5 (pp. 99–118) — Reading & Exercises Complete

## Compile command (always):

```bash
gcc -Wall -Wextra -Wpedantic -Werror -std=c17 -g file.c -o file && ./file
```

## Concepts Covered

* **6.1 The `while` Statement:** Entry-controlled loops, compound loop bodies (`{ }`), side effects in controlling/body expressions, and infinite loops (`while (1)`).
* **6.2 The `do` Statement:** Exit-controlled loops guaranteed to execute at least once, mandatory trailing semicolon, and defensive curly braces.
* **6.3 The `for` Statement & Comma Operator:** `expr1; expr2; expr3` execution cycle, standard `n`-iteration counting idioms, omitted header expressions (`for (;;)`), C99/C17 loop-header variable declarations and block scope, and left-to-right comma operator evaluation (`expr1, expr2`).
* **6.4 Exiting from a Loop:** Early loop termination with `break`, iteration skipping with `continue`, intra-function multi-level jumps with `goto`, and menu-driven command loops (`for (;;)` + `switch` + `return 0`).
* **6.5 The Null Statement:** Empty loop bodies (`;`) on a dedicated indented line and avoiding accidental semicolons after `if`, `while`, and `for` headers.

## High-Yield Takeaways & C Traps

* **Truthiness & Loop Invariants:** Any nonzero value (positive or negative) keeps a loop running; `0` terminates it. When a loop exits normally, its controlling expression is guaranteed to be false (`0`).
* **Prefix vs. Postfix Inside Loop Bodies vs. `for` Headers:**
  * Inside a loop body/condition, `i--` vs. `--i` shifts printed ranges by 1 (e.g., printing `3..1` vs. `2..0`).
  * In `expr3` of a `for` header (`i++` vs. `++i`), the expression's value is discarded and only its side effect runs, so both behave identically.
* **`do` vs. `while` Equivalence:** Moving `while (expr)` from the bottom of a `do` loop to the top is **not** equivalent when `expr` starts false (`0`). Exact conversion requires executing the loop body once *before* the `while` loop (as proven by `numdigits.c` for input `0`).
* **Priming Reads & Uninitialized Variables:** Entry-controlled sentinel loops (`sum.c`) require a priming `scanf` before the `while` header so the first test never reads an uninitialized variable (undefined behavior).
* **Classic `for`-Loop Traps:**
  * Writing `i == n` instead of `i < n` fails immediately whenever `i != n`, because `expr2` specifies when to *continue*, not when to *stop*.
  * Mixing `0`-based indexing with `<=` (`for (i = 0; i <= n; i++)`) causes an off-by-one error (`n + 1` iterations, exiting with `i == n + 1`).
  * Updating the counter both in `expr3` and inside the loop body causes double-stepping (or infinite loops when combined with integer division, as in Exercise 8).
* **C99/C17 `for`-Header Scope:** Variables declared in `expr1` (`for (int i = 0; ...)`) are scoped strictly to the loop, shadow any outer variable of the same name without modifying it, and must all share a single type.
* **Comma Operator (`expr1, expr2`):** Evaluates `expr1` for side effects and **discards** its result, then evaluates and returns `expr2` (so in `i > 0, j > 0`, only `j > 0` controls the loop).
* **`break` vs. `continue` vs. `goto`:**
  * `break` escapes only the **innermost** enclosing loop or `switch`.
  * `continue` works **only** in loops (never `switch`) and jumps to just before the closing `}`—meaning `expr3` in a `for` header **still executes**, whereas updates placed at the bottom of a `while` body are skipped.
  * `goto` jumps to any label (`label: ;`) within the **same function**, useful for escaping nested `switch`/loop blocks when `break` isn't enough.
* **Accidental Null Statements (`;`):** Placing `;` right after `if (...)`, `while (...)`, or `for (...)` terminates the control statement early so the indented line underneath executes unconditionally (or once after an empty loop finishes).
* **Defensive Braces & Trailing Newlines:** Always wrap `do` bodies in `{ }` so `while (expr);` isn't misread as a new `while` loop, and ensure source files end with a trailing newline (`\n`) to satisfy `-Wpedantic`/`-Werror`.

## Book Examples Typed & Tested

* `square.c` — Prints a right-aligned table of squares using a `while` loop (`%10d%10d`).
* `sum.c` — Sums a sentinel-terminated (`0`) series of integers using a priming `scanf` read.
* `numdigits.c` — Counts the digits of a nonnegative integer using a `do` loop so `0` reports `1` digit.
* `square2.c` — Prints a table of squares using a `for` loop.
* `square3.c` — Prints a table of squares using odd-number increments and the comma operator in a `for` header.
* `checking.c` — Interactive checkbook-balancing CLI combining an infinite `for (;;)` loop, `switch`, and `return 0` exit.

## Exercises Completed

* **Section 6.1:** Exercise 1
* **Section 6.2:** Exercise 2
* **Section 6.3:** Exercises 3, 4, 5, 6, 7, 8, 9
* **Section 6.4:** Exercises 10, 11, 12
* **Section 6.5:** Exercises 13, 14

## Next Up: Selected Programming Projects (Moderate & Hard)

* **Moderate:** Projects 2 (Euclid's GCD), 3 (Fraction reduction), 7 (`square3.c` refactor), 8 (One-month calendar)
* **Harder:** Projects 9 (`n`-month loan balance), 10 (Earliest date sentinel loop), 11 (Series approximation of `e`), 12 (Epsilon-convergence approximation of `e`)