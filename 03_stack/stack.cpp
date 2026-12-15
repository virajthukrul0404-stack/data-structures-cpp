#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * Stack: Last-In, First-Out (LIFO) container backed by std::vector.
 */
template <typename T>
class Stack {
private:
    std::vector<T> items_;

public:
    void push(const T& value) {
        items_.push_back(value);
    }

    void pop() {
        if (empty()) {
            throw std::out_of_range("Stack underflow");
        }
        items_.pop_back();
    }

    const T& peek() const {
        if (empty()) {
            throw std::out_of_range("Stack is empty");
        }
        return items_.back();
    }

    bool empty() const { return items_.empty(); }
    int size() const { return static_cast<int>(items_.size()); }
};

bool areParenthesesBalanced(const std::string& expr) {
    Stack<char> st;
    for (char ch : expr) {
        if (ch == '(' || ch == '{' || ch == '[') {
            st.push(ch);
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (st.empty()) return false;
            char top = st.peek();
            st.pop();
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '[')) {
                return false;
            }
        }
    }
    return st.empty();
}

int main() {
    Stack<int> s;
    s.push(10);
    s.push(20);
    s.push(30);
    assert(s.peek() == 30);
    s.pop();
    assert(s.peek() == 20);
    assert(s.size() == 2);

    assert(areParenthesesBalanced("{[a + (b * c)]}"));
    assert(!areParenthesesBalanced("{[(])}"));

    std::cout << "Stack and balanced parentheses tests passed.\n";
    return 0;
}
