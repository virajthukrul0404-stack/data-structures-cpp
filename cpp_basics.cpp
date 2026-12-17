// ============================================================================
// C++ Basics: Complete Reference Program (C++14 compatible)
// Covers core syntax, types, control flow, functions, containers, pointers,
// basic OOP (struct/class), STL utilities, and exception handling.
//
// Compile: g++ -std=c++14 -Wall -Wextra cpp_basics.cpp -o cpp_basics
// Run:     ./cpp_basics   (or .\cpp_basics.exe on Windows)
// ============================================================================

#include <algorithm>  // std::sort, std::find
#include <cassert>    // assert() for runtime sanity checks
#include <iostream>   // std::cout, std::endl
#include <map>        // std::map (ordered key-value pairs)
#include <stdexcept>  // std::runtime_error
#include <string>     // std::string
#include <utility>    // std::pair
#include <vector>     // std::vector (dynamic array)

// ----------------------------------------------------------------------------
// 1. Function Declarations (Prototypes)
// Declaring functions before main() lets us define them in any order below.
// ----------------------------------------------------------------------------
int add(int a, int b);
double add(double a, double b);              // Function overloading (same name, different types)
void incrementByValue(int x);                // Receives a copy; caller's variable is unchanged
void incrementByReference(int& x);           // Receives an alias; modifies caller's variable
int multiply(int a, int b = 2);              // Default argument: b defaults to 2 if omitted
void printVector(const std::vector<int>& v); // const& avoids copying without allowing edits
double safeDivide(double num, double den);   // Demonstrates throwing an exception

// ----------------------------------------------------------------------------
// 2. Structs & Classes (Object-Oriented Programming Basics)
// In C++, `struct` members are public by default; `class` members are private.
// ----------------------------------------------------------------------------

// A simple struct for grouping related public data.
struct Point {
    int x;
    int y;
};

// A class encapsulates private state and exposes a controlled public interface.
class BankAccount {
private:
    std::string owner_;
    double balance_;

public:
    // Constructor with member initializer list (preferred over assigning inside body)
    BankAccount(const std::string& owner, double initialBalance)
        : owner_(owner), balance_(initialBalance >= 0.0 ? initialBalance : 0.0) {}

    void deposit(double amount) {
        if (amount > 0.0) {
            balance_ += amount;
        }
    }

    bool withdraw(double amount) {
        if (amount > 0.0 && amount <= balance_) {
            balance_ -= amount;
            return true;
        }
        return false;
    }

    // `const` after the parameter list promises this method does not modify the object.
    double getBalance() const {
        return balance_;
    }

    const std::string& getOwner() const {
        return owner_;
    }
};

// ----------------------------------------------------------------------------
// 3. Topic Demonstrations
// ----------------------------------------------------------------------------

void demoVariablesAndTypes() {
    std::cout << "\n=== 1. Variables, Data Types & Constants ===\n";

    int age = 21;                  // Whole numbers
    double pi = 3.14159;           // Double-precision floating-point
    char grade = 'A';              // Single character (single quotes)
    bool isPassed = true;          // Boolean: true or false
    std::string name = "Viraj";    // Dynamic text string (double quotes)

    const int MAX_SCORE = 100;     // `const` prevents reassignment after initialization
    auto inferredCount = 5;        // `auto` deduces type (`int`) from the initializer

    // Explicit type conversion using static_cast (safer than C-style `(int)pi`)
    int truncatedPi = static_cast<int>(pi);

    assert(truncatedPi == 3);
    assert(MAX_SCORE == 100);
    assert(inferredCount == 5);

    std::cout << "Name: " << name << ", Age: " << age
              << ", Grade: " << grade << ", Passed: " << std::boolalpha << isPassed
              << ", truncatedPi: " << truncatedPi << '\n';
}

void demoOperators() {
    std::cout << "\n=== 2. Operators ===\n";

    int a = 10;
    int b = 3;

    // Arithmetic: +, -, *, /, % (modulo gives remainder for integers)
    assert(a + b == 13);
    assert(a - b == 7);
    assert(a * b == 30);
    assert(a / b == 3);  // Integer division truncates fractional part
    assert(a % b == 1);

    // Compound assignment & increment/decrement
    int x = 5;
    x += 3;  // x is now 8
    x++;     // x is now 9
    assert(x == 9);

    // Relational (==, !=, <, <=, >, >=) and logical (&&, ||, !)
    bool inRange = (x >= 1) && (x <= 10);
    assert(inRange);

    // Ternary operator: condition ? value_if_true : value_if_false
    std::string parity = (a % 2 == 0) ? "even" : "odd";
    assert(parity == "even");

    std::cout << "10 / 3 = " << (a / b) << " remainder " << (a % b)
              << ", 10 is " << parity << '\n';
}

void demoControlFlow() {
    std::cout << "\n=== 3. Control Flow (if / else / switch) ===\n";

    int score = 85;
    char letterGrade;

    if (score >= 90) {
        letterGrade = 'A';
    } else if (score >= 80) {
        letterGrade = 'B';
    } else if (score >= 70) {
        letterGrade = 'C';
    } else {
        letterGrade = 'F';
    }
    assert(letterGrade == 'B');

    // `switch` works on integral/enum types; always include `break` to avoid fall-through.
    int day = 3;
    std::string dayType;
    switch (day) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            dayType = "Weekday";
            break;
        case 6:
        case 7:
            dayType = "Weekend";
            break;
        default:
            dayType = "Invalid";
            break;
    }
    assert(dayType == "Weekday");

    std::cout << "Score " << score << " -> Grade " << letterGrade
              << ", Day " << day << " -> " << dayType << '\n';
}

void demoLoops() {
    std::cout << "\n=== 4. Loops (for, range-based for, while, do-while) ===\n";

    // Standard `for` loop: sum 1..5, skipping 3 with `continue`
    int sum = 0;
    for (int i = 1; i <= 5; ++i) {
        if (i == 3) {
            continue;  // Skip the rest of this iteration
        }
        sum += i;
    }
    assert(sum == 12);  // 1 + 2 + 4 + 5

    // `while` loop: executes while condition is true
    int countdown = 3;
    int ticks = 0;
    while (countdown > 0) {
        ++ticks;
        --countdown;
    }
    assert(ticks == 3);

    // `do-while` loop: always executes the body at least once
    int runs = 0;
    do {
        ++runs;
    } while (false);
    assert(runs == 1);

    // Range-based `for` loop with `break`
    std::vector<int> nums = {2, 4, 6, 7, 8};
    int firstOdd = -1;
    for (int n : nums) {
        if (n % 2 != 0) {
            firstOdd = n;
            break;  // Exit loop immediately
        }
    }
    assert(firstOdd == 7);

    std::cout << "Sum (skipping 3) = " << sum
              << ", First odd = " << firstOdd << '\n';
}

void demoFunctions() {
    std::cout << "\n=== 5. Functions (Value, Reference, Overloading, Defaults) ===\n";

    assert(add(2, 3) == 5);
    assert(add(1.5, 2.5) == 4.0);
    assert(multiply(5) == 10);     // Uses default b = 2
    assert(multiply(5, 4) == 20);  // Overrides default b

    int value = 10;
    incrementByValue(value);       // Does NOT change `value`
    assert(value == 10);

    incrementByReference(value);   // Modifies `value` directly
    assert(value == 11);

    std::cout << "After pass-by-value & pass-by-ref, value = " << value << '\n';
}

void demoContainers() {
    std::cout << "\n=== 6. Arrays, Strings & Vectors ===\n";

    // Fixed-size C-style array (size must be known at compile time)
    int fixedArr[3] = {10, 20, 30};
    assert(fixedArr[1] == 20);

    // std::string supports length, indexing, concatenation, and substrings
    std::string text = "Hello";
    text += " C++";
    assert(text.size() == 9);
    assert(text.substr(0, 5) == "Hello");

    // std::vector is a resizable array and is preferred over raw arrays
    std::vector<int> scores = {30, 10, 20};
    scores.push_back(40);
    std::sort(scores.begin(), scores.end());
    assert((scores == std::vector<int>{10, 20, 30, 40}));

    std::cout << "String: \"" << text << "\", Sorted vector: ";
    printVector(scores);
}

void demoPointersAndReferences() {
    std::cout << "\n=== 7. Pointers & References ===\n";

    int target = 42;
    int& ref = target;     // Reference: alias to `target` (must be initialized, never null)
    int* ptr = &target;    // Pointer: stores the memory address of `target`

    ref = 50;              // Changes `target` to 50
    assert(target == 50);

    if (ptr != nullptr) {  // Always verify pointer is non-null before dereferencing
        *ptr = 99;         // Dereference (`*ptr`) modifies `target`
    }
    assert(target == 99);

    std::cout << "target = " << target << ", *ptr = " << *ptr
              << ", address = " << ptr << '\n';
}

void demoOOP() {
    std::cout << "\n=== 8. Structs & Classes ===\n";

    Point p{3, 4};
    assert(p.x == 3 && p.y == 4);

    BankAccount account("Viraj", 100.0);
    account.deposit(50.0);
    bool withdrew = account.withdraw(30.0);
    bool overdrew = account.withdraw(500.0);

    assert(withdrew);
    assert(!overdrew);
    assert(account.getBalance() == 120.0);

    std::cout << "Point(" << p.x << ", " << p.y << "), "
              << account.getOwner() << " balance = " << account.getBalance() << '\n';
}

void demoStlAndExceptions() {
    std::cout << "\n=== 9. STL (pair, map) & Exception Handling ===\n";

    // std::pair groups two values together
    std::pair<std::string, int> item("apples", 4);
    assert(item.first == "apples" && item.second == 4);

    // std::map stores unique keys in sorted order
    std::map<std::string, int> inventory;
    inventory["apples"] = 4;
    inventory["bananas"] = 7;
    assert(inventory.at("bananas") == 7);

    // Exception handling with try / catch
    assert(safeDivide(10.0, 2.0) == 5.0);

    bool caughtError = false;
    try {
        safeDivide(10.0, 0.0);
    } catch (const std::runtime_error& err) {
        caughtError = true;
        std::cout << "Caught expected exception: " << err.what() << '\n';
    }
    assert(caughtError);
}

// ----------------------------------------------------------------------------
// 4. Entry Point
// ----------------------------------------------------------------------------
int main() {
    demoVariablesAndTypes();
    demoOperators();
    demoControlFlow();
    demoLoops();
    demoFunctions();
    demoContainers();
    demoPointersAndReferences();
    demoOOP();
    demoStlAndExceptions();

    std::cout << "\nAll C++ basics checks passed!\n";
    return 0;  // Returning 0 signals successful program execution to the OS
}

// ----------------------------------------------------------------------------
// 5. Function Definitions
// ----------------------------------------------------------------------------
int add(int a, int b) {
    return a + b;
}

double add(double a, double b) {
    return a + b;
}

void incrementByValue(int x) {
    ++x;  // Only modifies the local copy
}

void incrementByReference(int& x) {
    ++x;  // Modifies the original variable passed by the caller
}

int multiply(int a, int b) {
    return a * b;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
}

double safeDivide(double num, double den) {
    if (den == 0.0) {
        throw std::runtime_error("Division by zero");
    }
    return num / den;
}
