
#include <iostream>
using namespace std;

class Deque {
private:
    int arr[5];
    int front, rear;
    int size;

public:
    // Constructor
    Deque() {
        front = -1;
        rear = -1;
        size = 5;
    }

    // Check if deque is full
    bool isFull() {
        return (front == 0 && rear == size - 1) ||
               (front == rear + 1);
    }

    // Check if deque is empty
    bool isEmpty() {
        return front == -1;
    }

    // Insert at front
    void insertFront(int value) {

        if (isFull()) {
            cout << "Deque Overflow!" << endl;
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        }
        else if (front == 0) {
            front = size - 1;
        }
        else {
            front--;
        }

        arr[front] = value;

        cout << value << " inserted at front" << endl;
    }

    // Insert at rear
    void insertRear(int value) {

        if (isFull()) {
            cout << "Deque Overflow!" << endl;
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        }
        else if (rear == size - 1) {
            rear = 0;
        }
        else {
            rear++;
        }

        arr[rear] = value;

        cout << value << " inserted at rear" << endl;
    }

    // Delete from front
    void deleteFront() {

        if (isEmpty()) {
            cout << "Deque Underflow!" << endl;
            return;
        }

        cout << arr[front] << " deleted from front" << endl;

        if (front == rear) {
            front = rear = -1;
        }
        else if (front == size - 1) {
            front = 0;
        }
        else {
            front++;
        }
    }

    // Delete from rear
    void deleteRear() {

        if (isEmpty()) {
            cout << "Deque Underflow!" << endl;
            return;
        }

        cout << arr[rear] << " deleted from rear" << endl;

        if (front == rear) {
            front = rear = -1;
        }
        else if (rear == 0) {
            rear = size - 1;
        }
        else {
            rear--;
        }
    }

    // Display deque
    void display() {

        if (isEmpty()) {
            cout << "Deque is Empty!" << endl;
            return;
        }

        cout << "Deque elements: ";

        int i = front;

        while (true) {
            cout << arr[i] << " ";

            if (i == rear)
                break;

            i = (i + 1) % size;
        }

        cout << endl;
    }
};

int main() {

    Deque dq;

    dq.insertRear(10);
    dq.insertRear(20);
    dq.insertFront(5);
    dq.insertFront(1);

    dq.display();

    dq.deleteFront();
    dq.deleteRear();

    dq.display();

    dq.insertRear(30);
    dq.insertFront(2);

    dq.display();

    return 0;
}

