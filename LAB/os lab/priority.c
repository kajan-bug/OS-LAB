#include <stdio.h>

struct process {
    int id;
    int at;
    int bt;
    int priority;
    int ct;
    int tat;
    int wt;
    int done;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct process p[n];
    for(int i=0; i<n; i++) 
    {
        printf("Enter arrival time, burst time, and priority for process %d: ", i+1);
        scanf("%d %d %d", &p[i].at, &p[i].bt, &p[i].priority);
        p[i].id = i+1;
        p[i].ct = 0;
        p[i].tat = 0;
        p[i].wt = 0;
        p[i].done = 0;
    }

    int completed = 0, current_time = 0;

    printf("\nGantt Chart: ");

    while(completed < n) {
        int idx = -1;
        int highest_priority = 1e9;

        
        for(int i=0; i<n; i++) {
            if(p[i].at <= current_time && !p[i].done) {
                if(p[i].priority < highest_priority) {
                    highest_priority = p[i].priority;
                    idx = i;
                }
                else if(p[i].priority == highest_priority) { 
                    if(p[i].at < p[idx].at) idx = i;
                }
            }
        }
        if(idx == -1) { 
            current_time++;
            continue;
        }

        
        current_time += p[idx].bt;
        p[idx].ct = current_time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;
        p[idx].done = 1;
        completed++;

        printf("|p%d", p[idx].id); 
    }

    printf("|\n");

    
    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for(int i=0; i<n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].id, p[i].at, p[i].bt, p[i].priority, p[i].ct, p[i].tat, p[i].wt);
    }

    return 0;
}
