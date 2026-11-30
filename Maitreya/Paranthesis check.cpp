
#include <iostream>
#include <string>
using namespace std;

class Stack {
private:
    char arr[100];
    int top;

public:
    Stack() {
        top = -1;
    }

    void push(char ch) {
        if (top == 99) return;
        arr[++top] = ch;
    }

    char pop() {
        if (top == -1) return '\0';
        return arr[top--];
    }

    bool isEmpty() {
        return top == -1;
    }
};

bool isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

bool isBalanced(string exp) {
    Stack s;

    for (char ch : exp) {

        if (ch == '(' || ch == '{' || ch == '[') {
            s.push(ch);
        }

        else if (ch == ')' || ch == '}' || ch == ']') {

            if (s.isEmpty()) {
                return false;
            }

            char top = s.pop();

            if (!isMatching(top, ch)) {
                return false;
            }
        }
    }

    return s.isEmpty();
}

int main() {
    string exp;

    cout << "Enter expression: ";
    cin >> exp;

    if (isBalanced(exp)) {
        cout << "Parentheses are Balanced";
    }
    else {
        cout << "Parentheses are Not Balanced";
    }

    return 0;
}

