# Chapter 5 notes: Selection Statements, Tooling & LLDB

**Study Dates:** Saturday, Dec 26 – Wednesday, Dec 30, 2026  
**Scope Covered:** K. N. King Sections 5.1–5.3, LLDB, and CLI/Git Workflow

## 1. Developer Workflow, CLI & lldb Debugger

* **Strict C17 Debug Compilation:**
  ```bash
  clang -std=c17 -Wall -Wextra -pedantic -g -O0 file.c -o prog
  ```
  * `-g`: Generates debug symbols (`.dSYM` on macOS) so `lldb` maps assembly back to C line numbers and variable names.
  * `-O0`: Disables compiler optimizations so variables aren't optimized away while stepping.
* **Core `lldb` Commands:**
  * `b main` / `b 12`: Set a breakpoint at the first executable statement of `main` (or line 12).
  * `r`: Run the binary until it hits a breakpoint.
  * `n`: Step over (execute the arrowed `->` line and pause on the next line).
  * `fr v`: Print all local variables in the current stack frame (`frame variable`).
  * `c` / `q`: Continue execution / Quit `lldb`.
* **Uninitialized Stack Memory (Verified in `lldb`):**
  * Declaring `int seconds, hours, minutes;` reserves stack space containing leftover garbage values (`819296`, `0`, `26`). Reading uninitialized local variables before assignment is Undefined Behavior (UB).
  * **Rule:** Always write a value to a local variable (via `=` or `scanf`) on every execution path before reading it (never write `int a, max = a;` before `a` is initialized).
* **CLI Permissions & Atomic Git Commits:**
  * `chmod 600 file.c` -> `-rw-------` (owner read/write only); `644` -> `-rw-r--r--` (standard source); `755` -> `-rwxr-xr-x` (executables/folders).
  * `code -r file.c` opens a file in the active VS Code window and moves cursor focus straight into the editor (`Ctrl + `` ` switches to terminal; `Cmd + 1` switches back to editor).
  * Each separate `git commit` pushed to `main` with a verified Git email counts as 1 GitHub contribution.

## 2. K. N. King Chapter 5 (Sections 5.1–5.2) — Logical Expressions & `if` Statements

* **Operator Precedence Order (High -> Low):**
  1. Postfix `++` / `--` and Unary `!`
  2. Arithmetic (`*`, `/`, `%`, then `+`, `-`)
  3. Relational (`<`, `<=`, `>`, `>=`) — left-associative
  4. Equality (`==`, `!=`) — left-associative
  5. Logical AND (`&&`) — left-associative, short-circuits
  6. Logical OR (`||`) — left-associative, short-circuits
  7. Conditional ternary (`?:`) — right-associative
  8. Assignment (`=`, `+=`, `%=`, etc.) — right-associative
* **Chained Comparison Trap (`if (n >= 1 <= 10)`):**
  * Legal in C, but parses as `(n >= 1) <= 10`. Since `(n >= 1)` evaluates to `0` or `1`, the result is always `1` (true) for every integer `n`. Always write `n >= 1 && n <= 10`.
* **Short-Circuit Side Effects (`a && ++b > 0` and `a++ && ++b || c--`):**
  * When the left operand of `&&` is `0` (false), the right operand is never evaluated—any `++` or `--` side effects on the right side do not happen.
  * `&&` binds tighter than `||`: `a++ && ++b || c--` parses as `(a++ && ++b) || c--`. When `a == 0`, `a++` evaluates to `0` (increments `a` to `1`) and skips `++b`; because the left side of `||` is `0`, `c--` still executes.
* **The Dangling `else` & Compound Statement Rule:**
  * Indentation means nothing to C. An `else` always binds to the nearest preceding unmatched `if`.
  * An `if` without `{ }` governs only the very next single statement. Writing an unbraced `if (err) printf(...); return 0;` causes `return 0;` to execute unconditionally for valid inputs too. Always use `{ }` braces.
* **Conditional Operator (`?:`) Precedence & Associativity:**
  * `?:` has higher precedence than `=`. Assign on the left (`teenager = cond ? true : false;`), or assign the boolean expression directly:
    ```c
    teenager = (age >= 13 && age <= 19);
    ```
  * Nested `?:` groups right-to-left: `a > b ? a : b < c ? b : c + 1` -> `a > b ? a : (b < c ? b : (c + 1))`.
* **C99 `_Bool` / `bool` (`<stdbool.h>`) Normalization:**
  * Assigning any non-zero value to a `bool` (`bool flag = 42;`) converts and stores strictly `1` (not `42`).
  * Watch for `=` vs `==` inside conditions: `else if (flag = 0)` assigns `0` to `flag` and evaluates to false (`0`).

## 3. K. N. King Chapter 5 (Section 5.3) — The `switch` Statement

* **Controlling Expression & Constant Labels:**
  * `switch (expr)` requires an integer expression (including `char`, since characters are small integers in C; floating-point numbers and strings are illegal).
  * Every `case` label must be a constant integer expression (`case 1:`, `case 'A':`, `case 2 + 3:`)—variables (`case n:`) and ranges (`case 1..5:`) are illegal in standard C17. Duplicate case labels cause a compile error.
* **Fall-Through Behavior & `break`:**
  * A `case` label is just a jump target, not a closed block. Without `break;` (or `return`), execution falls straight through into the next case statement.
  * Intentional fall-through is used to group multiple cases sharing one action (`case 9: case 10: printf("Letter grade: A\n"); break;`).
  * Under `-Wall -Wextra`, accidental fall-through between non-empty cases triggers `-Wimplicit-fallthrough`.
* **The `default` Label:**
  * Executes when no case label matches the controlling expression. If `default:` is omitted and no case matches, the `switch` exits silently without doing anything.
  * Always include a `default:` branch (ending with `break;`) to catch unexpected values and silence `-Wswitch` compiler warnings.
* **Negative Remainder Rule in C99/C17 (`-1 % 3`):**
  * In C99 and C17, integer division truncates toward zero, so `-1 % 3` is guaranteed to evaluate to `-1` (unlike C89, where negative `%` sign was implementation-defined).

## 4. Chapter 5 Programming Project Gotchas (`GOTCHAS.md` Summary)

* **Independent Checks vs. `else if` Cascades:**
  * Use `else if` when branches are mutually exclusive (e.g., mapping a single 24-hour time into `00:00`, `< 12:00`, `12:00`, or `> 12:00`).
  * Use independent `if` statements when scanning multiple candidates to update a running minimum/maximum (`if (depart2 < min) { min = depart2; flight = 2; }`)—chaining with `else if` short-circuits and skips closer candidates later in the list.
* **Early-Exit Input Guards (`return 0;`):**
  * Validate out-of-range inputs (`if (grade < 0 || grade > 100) { ... return 0; }`) immediately after `scanf` before performing division/remainder math or entering `switch` blocks.
* **Integer Division for Range Grouping in `switch`:**
  * Normalize numeric ranges via integer division (`grade / 10` maps `90–99` to `9` and `100` to `10`), and normalize timestamps to minutes since midnight (`hour * 60 + minute`) so multi-hour comparisons reduce to simple integer subtraction.
* **`printf` Zero-Padding (`%.2d` vs. `%2d`):**
  * `%.2d` pads with leading zeros (`05`), whereas `%2d` pads with leading spaces (` 5`). Use `%.2d` for minutes (`9:05`) and two-digit years (`5/17/07`).