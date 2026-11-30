
#include <iostream>
using namespace std;

struct Stack {
    int arr[100];
    int top;
    int size;

    // Constructor
    Stack() {
        top = -1;
        size = 100;
    }

    // Push operation
    void push(int value) {
        if (top == size - 1) {
            cout << "Stack Overflow!" << endl;
            return;
        }

        arr[++top] = value;
    }

    // Pop operation
    void pop() {
        if (top == -1) {
            cout << "Stack Underflow!" << endl;
            return;
        }

        top--;
    }

    // Peek operation
    int peek() {
        if (top == -1) {
            cout << "Stack is Empty!" << endl;
            return -1;
        }

        return arr[top];
    }

    // Check if empty
    bool isEmpty() {
        return top == -1;
    }

    // Display stack
    void display() {
        if (isEmpty()) {
            cout << "Stack is Empty!" << endl;
            return;
        }

        for (int i = top; i >= 0; i--) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }
};

int main() {
    Stack s;

    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Stack elements: ";
    s.display();

    cout << "Top element: " << s.peek() << endl;

    s.pop();

    cout << "After pop: ";
    s.display();

    return 0;
}

