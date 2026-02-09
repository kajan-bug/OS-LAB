#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int pid;    // Process ID
    int btime;  // Burst Time
    int wtime;  // Waiting Time
    int ttime;  // Turnaround Time
} sp;

int main()
{
    int i, j, n, total_wtime = 0, total_ttime = 0;
    sp *p, temp;

    printf("\nSJF Scheduling...\n");
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    p = (sp *)malloc(n * sizeof(sp)); // Allocate memory for 'n' processes

    printf("\nEnter the burst times:\n");
    for (i = 0; i < n; i++)
    {
        printf("Process %d: ", i + 1);
        scanf("%d", &p[i].btime);
        p[i].pid = i + 1;
        p[i].wtime = 0;
        p[i].ttime = 0;
    }

    // Sorting based on burst time (SJF Scheduling)
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (p[i].btime > p[j].btime)
            {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    printf("\nProcess Scheduling\n");
    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");

    for (i = 0; i < n; i++)
    {
        if (i == 0)
            p[i].wtime = 0; // First process has zero waiting time
        else
            p[i].wtime = p[i - 1].wtime + p[i - 1].btime; // Waiting time = sum of previous burst times

        p[i].ttime = p[i].wtime + p[i].btime; // Turnaround time = Waiting time + Burst time

        total_wtime += p[i].wtime; // Sum of waiting times
        total_ttime += p[i].ttime; // Sum of turnaround times

        printf("%d\t\t%d\t\t%d\t\t%d\n", p[i].pid, p[i].btime, p[i].wtime, p[i].ttime);
    }

    printf("\nTotal Waiting Time: %d", total_wtime);
    printf("\nAverage Waiting Time: %.2f", (float)total_wtime / n);
    printf("\nTotal Turnaround Time: %d", total_ttime);
    printf("\nAverage Turnaround Time: %.2f\n", (float)total_ttime / n);

    free(p); // Free allocated memory
    return 0;
}
