#include <iostream> 
using namespace std;
#define MAX 5
int taskQueue[MAX];
int front = -1, rear = -1;

void insertFront(int task)
{
    if (front == -1)
        front = rear = 0;
    else
        front = (front + MAX - 1) % MAX;
    taskQueue[front] = task;
}

void insertRear(int task)
{
    if (front == -1)
        front = rear = 0;
    else
        rear = (rear + 1) % MAX;
    taskQueue[rear] = task;
}

int deleteFront()
{
    int task = taskQueue[front];
    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % MAX;
    return task;
}

void display()
{
    for (int i = front; i != rear; i = (i + 1) % MAX)
        cout << "T" << taskQueue[i] << " ";
    cout << "T" << taskQueue[rear] << endl;
}

int main()
{
    int n, urgency;
    cout << "Enter number of tasks: ";    

    if (!(cin >> n) || n < 1 || n > MAX)
    {
        cout << "Enter 1 to " << MAX << " tasks." << endl;
        return 0;
    }

    for (int task = 1; task <= n; task++)
    {
        cout << "Enter urgency for T" << task << " (1=urgent, 0=normal): ";

        if (!(cin >> urgency) || (urgency != 0 && urgency != 1))
            return 0;
        if (urgency == 1)
            insertFront(task);
        else
            insertRear(task);
            
    }

    cout << "\nTask Queue: ";
    display();
    cout << "\nTask Execution:" << endl;

    while (front != -1)
        cout << "Completed T" << deleteFront() << endl;

        
    return 0;
}
