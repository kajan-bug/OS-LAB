#include <stdio.h>



struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
};

int main() {
    int n, tq;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    for (int i = 0; i < n; i++)
    {

        p[i].id = i + 1;
        printf("Enter Arrival Time and Burst Time for Process %d: ", i + 1);
        scanf("%d %d", &p[i].arrivalTime, &p[i].burstTime);
        p[i].remainingTime = p[i].burstTime;
        p[i].completionTime = 0;
        
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int time = 0, completed = 0;
    int visited[n];
    for (int i = 0; i < n; i++) visited[i] = 0;

    int queue[100];   // ready queue
    int front = 0, rear = 0;

    // start with the first process that arrives
    int start = 0;
    for (int i = 1; i < n; i++) {
        if (p[i].arrivalTime < p[start].arrivalTime)
            start = i;
    }
    time = p[start].arrivalTime;
    queue[rear++] = start;  // just push into queue
    visited[start] = 1;

    while (completed < n) {
        int idx = queue[front++];   // take process from front

        if (p[idx].remainingTime <= tq) {
            time += p[idx].remainingTime;
            p[idx].remainingTime = 0;
            p[idx].completionTime = time;
            completed++;
        } else {
            time += tq;
            p[idx].remainingTime -= tq;
        }

        // add new arrivals to queue
        for (int i = 0; i < n; i++) {
            if (!visited[i] && p[i].arrivalTime <= time) {
                queue[rear++] = i;   // only rear++
                visited[i] = 1;
            }
        }

        // if still remaining, re-add to queue
        if (p[idx].remainingTime > 0) {
            queue[rear++] = idx;
        }

        // if queue becomes empty but processes remain, jump to next arrival
        if (front == rear && completed < n) {
            int next = -1;
            for (int i = 0; i < n; i++) {
                if (!visited[i]) {
                    if (next == -1 || p[i].arrivalTime < p[next].arrivalTime)
                        next = i;
                }
            }
            time = p[next].arrivalTime;
            queue[rear++] = next;   // just add
            visited[next] = 1;
        }
    }

    // calculate TAT and WT
    float totalWT = 0, totalTAT = 0;
    printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        p[i].turnaroundTime = p[i].completionTime - p[i].arrivalTime;
        p[i].waitingTime = p[i].turnaroundTime - p[i].burstTime;
        totalWT += p[i].waitingTime;
        totalTAT += p[i].turnaroundTime;
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].arrivalTime, p[i].burstTime,
               p[i].completionTime, p[i].turnaroundTime, p[i].waitingTime);
    }

    printf("\nAverage Waiting Time: %.2f", totalWT / n);
    printf("\nAverage Turnaround Time: %.2f\n", totalTAT / n);

    return 0;
}
