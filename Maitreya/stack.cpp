#include <iostream>
using namespace std;

#include <iostream>
using namespace std;

class Stack {
private:
    int arr[100];
    int top;
    int size;

public:
    Stack() {
        top = -1;
        size = 100;
    }

    void push(int value) {
        if (top == size - 1) {
            cout << "Stack Overflow!" << endl;
            return;
        }

        arr[++top] = value;
    }

    void pop() {
        if (top == -1) {
            cout << "Stack Underflow!" << endl;
            return;
        }

        top--;
    }

    int peek() {
        if (top == -1) {
            cout << "Stack is Empty!" << endl;
            return -1;
        }

        return arr[top];
    }

    bool isEmpty() {
        return top == -1;
    }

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

    s.display();

    cout << "Top element: " << s.peek() << endl;

    s.pop();

    s.display();

    return 0;
}

