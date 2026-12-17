# C++ Basics

Clean, self-contained C++ basics reference with both a runnable commented program and a quick-reference notes sheet.

## Files

| File | Description |
| --- | --- |
| [`cpp_basics.cpp`](cpp_basics.cpp) | Single runnable C++14 file covering all C++ basics with code, comments, and built-in `assert` checks |
| [`cpp_basics_notes.md`](cpp_basics_notes.md) | Concise basics-only notes and syntax summary |

## Topics Covered

1. Program structure & headers
2. Variables, fundamental data types, `const`, `auto`, and `static_cast`
3. Operators (arithmetic, relational, logical, ternary)
4. Control flow (`if`/`else`, `switch`)
5. Loops (`for`, range-based `for`, `while`, `do-while`, `break`, `continue`)
6. Functions (value vs reference, `const&`, overloading, default arguments)
7. Arrays, `std::string`, and `std::vector`
8. Pointers (`nullptr`) & references
9. `struct` & `class` basics (constructors, access specifiers, `const` methods)
10. Basic STL (`std::pair`, `std::map`, `std::sort`) & exception handling (`try`/`catch`)

## Compile & Run

Using `g++` (C++14 or newer):

```bash
g++ -std=c++14 -Wall -Wextra cpp_basics.cpp -o cpp_basics
./cpp_basics
```

On Windows (MinGW):

```powershell
g++ -std=c++14 -Wall -Wextra cpp_basics.cpp -o cpp_basics.exe
.\cpp_basics.exe
```
