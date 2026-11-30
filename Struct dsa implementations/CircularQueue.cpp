
#include <iostream>
using namespace std;

class CircularQueue {
private:
    int arr[5];
    int front, rear;
    int size;

public:
    // Constructor
    CircularQueue() {
        front = -1;
        rear = -1;
        size = 5;
    }

    // Insert element
    void enqueue(int value) {

        // Check if queue is full
        if ((rear + 1) % size == front) {
            cout << "Queue Overflow!" << endl;
            return;
        }

        // First element
        if (front == -1) {
            front = 0;
        }

        // Move rear circularly
        rear = (rear + 1) % size;

        arr[rear] = value;

        cout << value << " inserted" << endl;
    }

    // Delete element
    void dequeue() {

        // Check if queue is empty
        if (front == -1) {
            cout << "Queue Underflow!" << endl;
            return;
        }

        cout << arr[front] << " deleted" << endl;

        // Only one element present
        if (front == rear) {
            front = rear = -1;
        }
        else {
            // Move front circularly
            front = (front + 1) % size;
        }
    }

    // Display queue
    void display() {

        if (front == -1) {
            cout << "Queue is Empty!" << endl;
            return;
        }

        cout << "Queue elements: ";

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

    CircularQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    q.enqueue(50);

    q.display();

    q.dequeue();
    q.dequeue();

    q.display();

    q.enqueue(60);
    q.enqueue(70);

    q.display();

    return 0;
}

