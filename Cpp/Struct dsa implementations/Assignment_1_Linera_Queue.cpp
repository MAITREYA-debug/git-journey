#include <iostream>
using namespace std;
#define MAX 5
struct Job
{
    int id, arrival, burst;
};

Job queue[MAX];
int front = 0, rear = -1;


void enqueue(Job job)
{
    queue[++rear] = job;
}

Job dequeue()
{
    return queue[front++];
}

Job SortBYArrival(Job jobs[], int n)
{
    for (int i = 1; i < n; i++)
    {
        Job job = jobs[i];
        int j = i - 1;

        while (j >= 0 && jobs[j].arrival > job.arrival) //  keeps making a job left shift till its arrival time smaller than its adjacent right job
        {
            jobs[j + 1] = jobs[j];
            j--;
        }
        jobs[j + 1] = job; // sets the saved job to its correct position by the arrival time
    }
}

int main()
{
    Job jobs[MAX];
    int n, time = 0;
    cout << "Enter number of jobs: ";
    if (!(cin >> n) || n < 1 || n > MAX)
    {
        cout << "Enter 1 to " << MAX << " jobs." << endl;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        jobs[i].id = i + 1;
        
        cout << "Enter arrival time for J" << i + 1 << ": ";
        if (!(cin >> jobs[i].arrival) || jobs[i].arrival < 0) return 0;
        
        cout << "Enter burst time for J" << i + 1 << ": ";
        if (!(cin >> jobs[i].burst) || jobs[i].burst < 1) return 0;
    }

    SortBYArrival(jobs, n);
  

    for (int i = 0; i < n; i++)
        enqueue(jobs[i]);
    cout << "\nJob\tAT\tBT\tCT\tTAT\tWT" << endl;

    while (front <= rear)
    {
        Job job = dequeue(); // get the job from front with each iteration

        if (time < job.arrival) time = job.arrival;

        time += job.burst;WW    
        int turnaround = time - job.arrival;
        int waiting = turnaround - job.burst;


        cout << "J" << job.id << "\t" << job.arrival << "\t" << job.burst
             << "\t" << time << "\t" << turnaround << "\t" << waiting << endl;
    }

    return 0;
}
