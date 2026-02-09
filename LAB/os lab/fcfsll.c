#include <stdio.h>
#include <stdlib.h>

// Define a Process node
struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int completionTime;
    int waitingTime;
    int turnaroundTime;
    struct Process* next;
};

// Create a new process node
struct Process* createProcess(int pid, int arrivalTime, int burstTime) {
    struct Process* newProcess = (struct Process*)malloc(sizeof(struct Process));
    newProcess->pid = pid;
    newProcess->arrivalTime = arrivalTime;
    newProcess->burstTime = burstTime;
    newProcess->completionTime = 0;
    newProcess->waitingTime = 0;
    newProcess->turnaroundTime = 0;
    newProcess->next = NULL;
    return newProcess;
}

// Insert process at end
void insertProcess(struct Process** head, int pid, int arrivalTime, int burstTime) {
    struct Process* newProcess = createProcess(pid, arrivalTime, burstTime);

    if (*head == NULL) {
        *head = newProcess;
        return;
    }

    struct Process* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newProcess;
}

// FCFS scheduling logic
void calculateFCFS(struct Process* head) {
    int currentTime = 0;
    struct Process* temp = head;

    while (temp != NULL) {
        if (currentTime >= temp->arrivalTime) {
            printf("Time %d: Process starts (Arrival: %d, Burst: %d)\n", currentTime, temp->arrivalTime, temp->burstTime);

            temp->completionTime = currentTime + temp->burstTime;
            temp->turnaroundTime = temp->completionTime - temp->arrivalTime;
            temp->waitingTime = temp->turnaroundTime - temp->burstTime;

            currentTime = temp->completionTime;

            printf("Time %d: Process ends\n", currentTime);
            temp = temp->next;
        } else {
            printf("Time %d: CPU idle\n", currentTime);
            currentTime++;  // simulate idle time
        }
    }
}

// Display result
void display(struct Process* head) {
    printf("PID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n");
    struct Process* temp = head;
    while (temp != NULL) {
        printf("%d\t%d\t%d\t%d\t\t%d\t\t%d\n",
               temp->pid,
               temp->arrivalTime,
               temp->burstTime,
               temp->completionTime,
               temp->turnaroundTime,
               temp->waitingTime);
        temp = temp->next;
    }
}

// Main function
int main() {
    struct Process* head = NULL;
    int n, i, arrival, burst;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++) {
        printf("Enter Arrival Time and Burst Time for Process %d: ", i);
        scanf("%d %d", &arrival, &burst);
        insertProcess(&head, i, arrival, burst);
    }

    calculateFCFS(head);
    display(head);

    return 0;
}
