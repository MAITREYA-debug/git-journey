
#include <iostream>
using namespace std;

class LinearQueue {
private:
    int arr[5];
    int front, rear;
    int size;

public:
    // Constructor
    LinearQueue() {
        front = -1;
        rear = -1;
        size = 5;
    }

    // Insert element
    void enqueue(int value) {
        if (rear == size - 1) {
            cout << "Queue Overflow!" << endl;
            return;
        }

        if (front == -1) {
            front = 0;
        }

        rear++;
        arr[rear] = value;

        cout << value << " inserted" << endl;
    }

    // Delete element
    void dequeue() {
        if (front == -1 || front > rear) {
            cout << "Queue Underflow!" << endl;
            return;
        }

        cout << arr[front] << " deleted" << endl;
        front++;

        if (front > rear) {
            front = rear = -1;
        }
    }

    // Display queue
    void display() {
        if (front == -1) {
            cout << "Queue is Empty!" << endl;
            return;
        }

        cout << "Queue elements: ";

        for (int i = front; i <= rear; i++) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }
};

int main() {
    LinearQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);

    q.display();

    q.dequeue();
    q.dequeue();

    q.display();

    q.enqueue(50);
    q.display();

    return 0;
}

