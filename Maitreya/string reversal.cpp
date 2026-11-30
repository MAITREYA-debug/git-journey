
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
        if (top == 99) {
            cout << "Stack Overflow!" << endl;
            return;
        }

        arr[++top] = ch;
    }

    char pop() {
        if (top == -1) {
            return '\0';
        }

        return arr[top--];
    }

    bool isEmpty() {
        return top == -1;
    }
};

int main() {
    Stack s;
    string str;

    cout << "Enter a string: ";
    cin >> str;

    // Push characters
    for (char ch : str) {
        s.push(ch);
    }

    // Pop characters to reverse
    cout << "Reversed string: ";

    while (!s.isEmpty()) {
        cout << s.pop();
    }

    return 0;
}

