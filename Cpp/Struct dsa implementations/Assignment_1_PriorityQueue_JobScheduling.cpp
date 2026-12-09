#include <iostream>

using namespace std;
#define MAX 5
struct Job
{
    int id, arrival, burst, priority;
};

Job queue[MAX];
int count = 0;

void enqueue(Job job)
{
    int i = count - 1;
    while (i >= 0 && queue[i].priority > job.priority)
    {
        queue[i + 1] = queue[i];
        i--;
    }
    queue[i + 1] = job;
    count++;
}

Job dequeue()
{
    Job job = queue[0];
    for (int i = 1; i < count; i++)
        queue[i - 1] = queue[i];
    count--;
    return job;
}

void SortBYArrival(Job jobs[], int n)
{
    for (int i = 1; i < n; i++)
    {
        Job job = jobs[i];
        int j = i - 1;

        while (j >= 0 && jobs[j].arrival > job.arrival)
        {
            jobs[j + 1] = jobs[j];
            j--;
        }
        jobs[j + 1] = job;
    }
}

int main()
{
    Job jobs[MAX];
    int n, time = 0, next = 0;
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
        if (!(cin >> jobs[i].arrival) || jobs[i].arrival < 0)
            return 0;
        cout << "Enter burst time for J" << i + 1 << ": ";
        if (!(cin >> jobs[i].burst) || jobs[i].burst < 1)
            return 0;

        cout << "Enter priority for J" << i + 1 << " (1 is highest): ";
        if (!(cin >> jobs[i].priority) || jobs[i].priority < 1)
            return 0;
    }

    SortBYArrival(jobs, n);

    cout << "\nJob\tPriority\tStart\tFinish" << endl;

    while (next < n || count > 0)
    {
        if (count == 0 && time < jobs[next].arrival)
            time = jobs[next].arrival;
            
        while (next < n && jobs[next].arrival <= time)
            enqueue(jobs[next++]);

        Job job = dequeue();
        cout << "J" << job.id << "\t" << job.priority << "\t\t" << time;
        time += job.burst;
        cout << "\t" << time << endl;
    }
    
    return 0;
}
