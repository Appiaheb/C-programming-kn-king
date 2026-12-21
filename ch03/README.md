# Chapter 3: Formatted Input/Output

Study notes and key takeaways from Chapter 3 of *C Programming: A Modern Approach* (2nd Edition) by K. N. King.

---

## 1. `printf` Conversion Specifications

General form: **`%[-][m][.p]X`**

* **`-` (left justification)**: Pads spaces on the **right** instead of the left. Only has a visible effect when a minimum field width `m` is given.
* **`m` (minimum field width)**: Pads with spaces if the output has fewer than `m` characters; if the output is wider, C prints all of it without truncating.
* **`.p` (precision)**:
  * `%d` / `%.Nd`: Minimum digits shown; pads leading zeros (`%.2d` on `3` → `03`, `%.4d` on `2026` → `2026`).
  * `%.Pf`: Exact digits after the decimal point (rounds; `%.0f` hides the decimal point too).
  * `%.Pe`: Exact digits after the decimal point in scientific notation (`e+01` / `e-06`).
  * `%.Pg`: Maximum **significant digits** (not fractional digits); switches to `e` if exponent `< -4` or `>= p`, and strips trailing zeros by default.

### Minimum Field Width (`%mX`) vs. Precision (`%.pX`) for Integers

`2` in `%2d` sits in the **minimum field width (`m`)** slot—not precision (`.p`).

* **Minimum Field Width (`%2d`)**: Has **no dot**. Pads with **spaces** on the left to reach at least 2 characters (`5` prints as `·5`).
* **Precision (`%.2d`)**: Has a **dot**. Pads with **leading zeros** to reach at least 2 digits (`5` prints as `05`).
* **Combined (`%5.2d`)**: Uses both—first pads with zeros to 2 digits (`05`), then pads with spaces on the left to reach a total width of 5 characters (`···05`).
* **Left-Justified Combined (`%-5.2d`)**: On `7`, `.2` pads with a leading zero (`07`), and `-5` adds 3 trailing spaces on the right (`07···`).
* **Right-Justified Combined (`%4.3d`)**: On `7`, `.3` pads with leading zeros (`007`), and `4` adds 1 leading space on the left (`·007`).

---

## 2. `scanf` Format Strings & Buffer Mechanics

* **Leading whitespace rule**: `%d`, `%i`, `%f`, `%e`, `%g` automatically skip leading whitespace (`' '`, `'\t'`, `'\n'`) before reading.
* **Whitespace characters in the format string**: A space `' '` matches **zero or more** whitespace characters—useful *before* literal delimiters (`"%d /%d"`, `"%d -%d"`, `"%d +%d"`, `"(%d )"`).
* **Trailing whitespace trap**: A space at the **end** of a format string (like `"%f "`) forces `scanf` to keep reading past `\n` until it sees a non-whitespace character or EOF.
* **Literal characters**: Must match the input buffer character-for-character. On a mismatch (e.g., seeing `' '` when expecting `'/'`), `scanf` stops immediately, leaving remaining variables uninitialized (undefined behavior if read later).
* **Type-mismatch partial reads**: `scanf` stops a number at the first character that cannot belong to it, leaving the rest in the buffer (e.g., `"%d%f%d"` on `10.3 5 6\n` → `10`, `0.3`, `5`, with `" 6\n"` left behind).
* **Address-of operator**: Always pass `&var` for scalar variables (`int`, `float`).

---

## 3. Quick Patterns

| Pattern | Format String | Why It Works |
| :--- | :--- | :--- |
| Tolerant slash/hyphen/plus input | `"%d /%d /%d"`, `"%d /%d +%d /%d"` | Skips optional spaces before delimiters; `%d` skips spaces after. |
| Zero-padded dates & codes | `"%.4d%.2d%.2d"`, `"%.3d.%.3d.%.4d"` | Formatting belongs in `printf`, not `scanf` (integers don't store leading zeros). |
| Aligned 4×4 numeric grid | `"%2d %2d %2d %2d\n"` | Keeps 1-digit and 2-digit numbers lined up vertically. |

---

## 4. Common Pitfalls Checklist

* Reading an uninitialized variable after a failed `scanf` match.
* Assuming `"%f,%f"` and `"%f, %f"` differ on `10.2 , 9.8` (both fail on the space before `,`).
* Using `\t\t` right after a wide formatted field like `$%7.2f` (8 chars total), which can jump past a tab stop.
* Testing magic-square sums only on a magic square (shifted column variables can stay hidden until tested on `1..16` in order).
