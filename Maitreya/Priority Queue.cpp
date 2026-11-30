
#include <iostream>
using namespace std;

class PriorityQueue {
private:
    int arr[5];
    int priority[5];
    int front, rear;
    int size;

public:
    // Constructor
    PriorityQueue() {
        front = -1;
        rear = -1;
        size = 5;
    }

    // Insert element with priority
    void enqueue(int value, int p) {

        if (rear == size - 1) {
            cout << "Priority Queue Overflow!" << endl;
            return;
        }

        if (front == -1) {
            front = 0;
        }

        rear++;

        arr[rear] = value;
        priority[rear] = p;

        cout << value << " inserted with priority "
             << p << endl;
    }

    // Delete element with highest priority
    void dequeue() {

        if (front == -1) {
            cout << "Priority Queue Underflow!" << endl;
            return;
        }

        int highest = front;

        // Find highest priority
        for (int i = front + 1; i <= rear; i++) {
            if (priority[i] < priority[highest]) {
                highest = i;
            }
        }

        cout << arr[highest] << " deleted with priority "
             << priority[highest] << endl;

        // Shift remaining elements
        for (int i = highest; i < rear; i++) {
            arr[i] = arr[i + 1];
            priority[i] = priority[i + 1];
        }

        rear--;

        if (rear < front) {
            front = rear = -1;
        }
    }

    // Display queue
    void display() {

        if (front == -1) {
            cout << "Priority Queue is Empty!" << endl;
            return;
        }

        cout << "Priority Queue:" << endl;

        for (int i = front; i <= rear; i++) {
            cout << "Element: " << arr[i]
                 << " | Priority: " << priority[i]
                 << endl;
        }
    }
};

int main() {

    PriorityQueue pq;

    pq.enqueue(10, 3);
    pq.enqueue(20, 1);
    pq.enqueue(30, 2);
    pq.enqueue(40, 1);

    pq.display();

    cout << "\nDeleting elements:\n";

    pq.dequeue();
    pq.dequeue();

    pq.display();

    return 0;
}

