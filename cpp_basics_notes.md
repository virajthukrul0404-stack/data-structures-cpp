# C++ Basics — Quick Reference Notes

A concise summary of fundamental C++ concepts and syntax. For runnable, commented examples of every topic below, see [`cpp_basics.cpp`](cpp_basics.cpp).

---

## 1. Program Structure

- `#include <iostream>` brings in standard input/output (`std::cout`, `std::cin`).
- `int main()` is the entry point of every C++ program; returning `0` indicates success.
- Statements end with `;`, and blocks are enclosed in `{ ... }`.

---

## 2. Variables, Data Types & Constants

| Type | Purpose | Example |
| --- | --- | --- |
| `int` | Whole integers | `int age = 21;` |
| `double` | Floating-point decimals | `double pi = 3.14159;` |
| `char` | Single character (single quotes) | `char grade = 'A';` |
| `bool` | Boolean (`true` / `false`) | `bool ok = true;` |
| `std::string` | Text (`<string>`, double quotes) | `std::string name = "Viraj";` |

- **`const`**: Declares a read-only variable (`const int MAX = 100;`).
- **`auto`**: Deduces the variable's type from its initializer (`auto count = 5;`).
- **Casting**: Prefer `static_cast<int>(pi)` over C-style `(int)pi`.

---

## 3. Operators

- **Arithmetic**: `+`, `-`, `*`, `/`, `%` (integer remainder; `10 / 3 == 3`, `10 % 3 == 1`).
- **Assignment**: `=`, `+=`, `-=`, `*=`, `/=`.
- **Increment / Decrement**: `++x`, `x++`, `--x`, `x--`.
- **Relational**: `==`, `!=`, `<`, `<=`, `>`, `>=`.
- **Logical**: `&&` (AND), `||` (OR), `!` (NOT).
- **Ternary**: `condition ? valueIfTrue : valueIfFalse`.

---

## 4. Control Flow

- **`if` / `else if` / `else`**: Branches based on boolean conditions.
- **`switch`**: Branches on integral or enum values. Always end each `case` with `break` (unless fall-through is intentional) and include a `default` branch.

---

## 5. Loops

- **`for (init; condition; step)`**: Best when the number of iterations is known.
- **Range-based `for (auto item : container)`**: Iterates cleanly over arrays, strings, and STL containers.
- **`while (condition)`**: Checks the condition before each iteration.
- **`do { ... } while (condition);`**: Runs the body at least once before checking the condition.
- **`break`** exits the loop immediately; **`continue`** skips to the next iteration.

---

## 6. Functions

- **Prototype vs Definition**: Declare the signature before `main()` so functions can be defined later.
- **Pass by value (`int x`)**: Copies the argument; caller's variable is unchanged.
- **Pass by reference (`int& x`)**: Passes an alias; modifies the caller's variable.
- **Pass by `const` reference (`const std::vector<int>& v`)**: Avoids copying large objects while preventing modification.
- **Default arguments**: `int multiply(int a, int b = 2);`.
- **Function overloading**: Multiple functions with the same name and different parameter lists.

---

## 7. Arrays, Strings & Vectors

- **Fixed array**: `int arr[3] = {10, 20, 30};` — fixed compile-time size.
- **`std::string`**: Supports `.size()`, indexing `s[i]`, concatenation `+`, and `.substr(pos, len)`.
- **`std::vector<T>`**: Dynamic resizable array (`push_back`, `size`, `std::sort(v.begin(), v.end())`). Preferred over raw arrays in modern C++.

---

## 8. Pointers & References

- **Reference (`int& ref = target;`)**: An alias that must be initialized when declared and cannot be null or rebound.
- **Pointer (`int* ptr = &target;`)**: Holds a memory address (`&` gets address, `*` dereferences). Always check `ptr != nullptr` before dereferencing.

---

## 9. Structs & Classes (OOP Basics)

- **`struct`**: Members are `public` by default — ideal for simple data bundles.
- **`class`**: Members are `private` by default — enforces encapsulation.
- **Constructor**: Initializes member variables (prefer member initializer lists `: member_(val)`).
- **`const` member function**: `double getBalance() const;` promises not to mutate the object.

---

## 10. Basic STL & Exception Handling

- **`std::pair<A, B>`**: Holds two values (`p.first`, `p.second`).
- **`std::map<K, V>`**: Ordered associative container mapping unique keys to values.
- **`std::sort(begin, end)`**: Sorts a range in $O(n \log n)$ time.
- **Exceptions (`try` / `catch` / `throw`)**: Throw standard exceptions like `std::runtime_error` on invalid states and catch by `const` reference.

---

## 11. Common Pitfalls to Avoid

- **Uninitialized variables**: Always initialize local primitives (`int x = 0;`) before reading them.
- **Integer division**: `5 / 2` evaluates to `2`; cast at least one operand (`5.0 / 2`) for decimal division.
- **`=` vs `==`**: `=` assigns a value while `==` compares values.
- **Out-of-bounds indexing**: `v[i]` does not bounds-check; use `v.at(i)` when bounds safety matters.
- **`'\n'` vs `std::endl`**: Prefer `'\n'` in loops because `std::endl` flushes the output buffer every time.

---

## 12. Useful `g++` Compiler Flags

- `-std=c++14` (or `-std=c++17`): Selects the C++ language standard.
- `-Wall -Wextra`: Enables common compiler warnings to catch bugs early.
- `-O2`: Turns on standard optimizations for faster execution.
- `-o output_name`: Names the compiled executable file.
