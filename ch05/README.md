# Day 1 Study Notes — Tooling, LLDB & K. N. King Ch. 5 (Sections 5.1–5.2)
**Date:** Saturday, Dec 26, 2026 | **Focus:** LLDB, CLI/Git Workflow, Logical Expressions & `if` Statements

---

## 1. Developer Workflow, CLI & `lldb` Debugger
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
  * Declaring `int seconds, hours, minutes;` reserves stack space containing leftover garbage values (`819296`, `0`, `26`). Reading uninitialized local variables before assignment is **Undefined Behavior (UB)**.
* **CLI Permissions & Atomic Git Commits:**
  * `chmod 600 file.c` $\rightarrow$ `-rw-------` (owner read/write only); `644` $\rightarrow$ `-rw-r--r--` (standard source); `755` $\rightarrow$ `-rwxr-xr-x` (executables/folders).
  * `code -r file.c` opens a file in the active VS Code window and moves cursor focus straight into the editor (`Ctrl + `` ` `` switches to terminal; `Cmd + 1` switches back to editor).
  * Each separate `git commit` pushed to `main` with a verified Git email counts as **1 GitHub contribution**.

---

## 2. K. N. King Chapter 5 (Sections 5.1–5.2) — Core Rules & Traps
* **Operator Precedence Order (High $\rightarrow$ Low):**
  1. Postfix `++` / `--` and Unary `!`
  2. Arithmetic (`*`, `/`, `%`, then `+`, `-`)
  3. Relational (`<`, `<=`, `>`, `>=`) — left-associative
  4. Equality (`==`, `!=`) — left-associative
  5. Logical AND (`&&`) — left-associative, short-circuits
  6. Logical OR (`||`) — left-associative, short-circuits
  7. Conditional ternary (`?:`) — **right-associative**
  8. Assignment (`=`, `+=`, `%=`, etc.) — **right-associative**
* **Chained Comparison Trap (`if (n >= 1 <= 10)`):**
  * Legal in C, but parses as `(n >= 1) <= 10`. Since `(n >= 1)` evaluates to `0` or `1`, the result is **always `1` (true)** for every integer `n`. Always write `n >= 1 && n <= 10`.
* **Short-Circuit Side Effects (`a++ && ++b || c--`):**
  * `&&` binds tighter than `||`: parsed as `(a++ && ++b) || c--`.
  * When `a == 0`, `a++` evaluates to `0` (increments `a` to `1`) and skips `++b`. Because the left side of `||` is `0`, `c--` **still executes** (`c` decrements from `2` to `1`).
* **The Dangling `else` Rule:**
  * Indentation means nothing to C. An `else` always binds to the **nearest preceding unmatched `if`**. Always use `{ }` braces when nesting `if` statements.
* **Conditional Operator (`?:`) Precedence & Associativity:**
  * `?:` has higher precedence than `=`. Assign on the left (`teenager = cond ? true : false;`), or better yet, assign the boolean expression directly:
    ```c
    teenager = (age >= 13 && age <= 19);
    ```
  * Nested `?:` groups right-to-left: `a > b ? a : b < c ? b : c + 1` $\rightarrow$ `a > b ? a : (b < c ? b : (c + 1))`.
* **C99 `_Bool` / `bool` (`<stdbool.h>`) Normalization:**
  * Assigning any non-zero value to a `bool` (`bool flag = 42;`) converts and stores strictly **`1`** (not `42`).
  * Watch for `=` vs `==` inside conditions: `else if (flag = 0)` assigns `0` to `flag` and evaluates to false (`0`).
