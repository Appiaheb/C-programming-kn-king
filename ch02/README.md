# Chapter 2: C Fundamentals — High-Yield Review Notes

## 1. The 4-Stage Build Pipeline & Compiler Flags
When running `gcc -Wall -Wextra -pedantic -std=c17 -g file.c -o file`:
1. **Preprocessing (`cpp`):** Expands `#include <stdio.h>` and `#define` macros; strips comments.
2. **Compilation:** Translates C into CPU-specific Assembly and checks syntax/types.
3. **Assembly (`as`):** Converts Assembly into binary machine code (`.o` object file).
4. **Linking (`ld`):** Combines `.o` code with standard library functions (`printf`, `scanf`) into an executable (`./file`).

* **C89 vs. C99/C17 Differences:**
  * `return 0;` at the end of `main` is required in C89, optional (implicit `0`) in C99/C17.
  * `//` single-line comments and declaring variables mid-function are legal in C99/C17, illegal in strict C89.
  * `-pedantic` enforces strict ISO C rules, including ending every non-empty file with a newline (`-Wnewline-eof`).

## 2. Variables, Types, Identifiers & Tokens
* **Integer vs. Floating-Point Division:** `4 / 3` truncates to `1` in C. Always append `.0f` (`4.0f / 3.0f`) when you need a `float` result.
* **Macros (`#define`):** Always wrap macro expressions in parentheses (e.g., `#define SCALER (4.0f / 3.0f)`) to prevent operator-precedence bugs when expanded.
* **Identifiers & Keywords:**
  * Must start with a letter or underscore (never a digit like `100_bottles`).
  * Avoid leading underscores (`_var`) and adjacent underscores (`a__b`)—reserved for compiler/library internals.
  * C is case-sensitive (`while` and `for` are keywords; `If` is not).
* **Tokens:** Smallest indivisible units of a C program (`answer`, `=`, `(`, `3`, `*`, `q`, `;`). Spaces are only required when removing them would merge two tokens (`int main`, `return 0`) or change string output.

## 3. Exercises (1–10) Takeaways
* **Ex 1–2:** Preprocessor directives (`#include`) have no semicolons; statements inside `main` end with `;`. Watch embedded `\n` positions inside `printf` strings.
* **Ex 3:** Variables can be initialized at declaration (`int height = 8;`), and expressions can be evaluated directly inside `printf` arguments.
* **Ex 4:** Reading uninitialized local variables triggers `-Wuninitialized` and **Undefined Behavior** (stack garbage).
* **Ex 5–7:** Valid identifier rules, why `__` is reserved, and recognizing lowercase C keywords (`for`, `while`).
* **Ex 8–10:** Counting lexical tokens (`14` tokens in `answer=(3*q-p*p)/3;`), spacing operators for readability, and identifying token-separating spaces.

## 4. Programming Projects (1–8) Patterns
* **Project 1 (Checkmark):** Multi-line ASCII formatting using explicit `\n` breaks.
* **Projects 2–3 (Sphere Volume):** Using `#define` constants, `4.0f / 3.0f` floating-point division, and `scanf("%f", &radius)`.
* **Project 4 (5% Tax):** Formatting currency cleanly with `$%.2f`.
* **Projects 5–6 (Horner's Rule):** Refactoring `3x^5 + 2x^4 - 5x^3 - x^2 + 7x - 6` into `((((3 * x + 2) * x - 5) * x - 1) * x + 7) * x - 6` to cut multiplications from 15 down to 5.
* **Project 7 (Dollar Bills):** Greedy change breakdown using integer division (`/`) and updating `remainder = remainder - (count * denom)`.
* **Project 8 (Loan Balance):** Converting annual % rate to monthly decimal rate (`(rate / 100.0f) / 12.0f`) and applying interest before/alongside monthly payment reduction across 3 consecutive months.
