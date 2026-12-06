#include <iostream>

// QUEUES Circular Queue Program.... #include<iostream>
using namespace std;
#define MAX    5
 struct process {
    int id;
    int bt;
};
process queue[MAX];
int front = -1, rear = -1;
void enqueue(process value)
{
    if ((rear + 1) % MAX == front)
    {
        cout << "Queue is full";
        return;
    }
    if (front == -1)
    {
        front = 0;
    }
    rear = (rear + 1) % MAX;
    queue[rear] = value;
    return;
}
process dequeue()
{
    process cpu = queue[front];
    if (front == rear)
    {
        front = rear = -1;
    }
    else
    {
        front = (front + 1) % MAX;
    }
    return cpu;
}

void display()
{
    int i;
    if (front == -1)
    {
        cout << "Queue is empty";
        return;
    }
    for (i = front; i != rear; i = (i + 1) % MAX)
    {
        cout << queue[i].id << " ";
    }
    cout << queue[rear].id << " ";
}
int main()
{
    int n, i;
    int quantum;
    process p;
    cout << "Enter number of processes:";
    cin >> n;
    if (n < 1 || n > MAX)
    {
        cout << "Invalid number of process" << endl;
        return 0;
    }
    for (i = 1; i <= n; i++)
    {
        p.id = i;
        cout << "Enter Burst Time for Process p" << i << " " << endl;
        cin >> p.bt;
        if (p.bt < 1)
        {
            cout << "Burst time must be positive value" << endl;
            return 0;
        }
        enqueue(p);
    }
    cout << "Enter time quantum" << endl;
    cin >> quantum;
    if (quantum < 1)
    {
        cout << "Time quantum must be positive" << endl;
        return 0;
    }
    cout << "Process Queue:" << endl;
    display();
    cout << "Process Execution:" << endl;
    while (front != -1)
    {
        p = dequeue();
        if (p.bt > quantum)
        {
            p.bt = p.bt - quantum;
            cout << "Remaining Burst Time for Process:" << p.id << "is" << p.bt << endl;
            enqueue(p);
        }

        else
        {
            p.bt = 0;
            cout << "Process No." << p.id << "Completed" << endl;
        }
    }
}
