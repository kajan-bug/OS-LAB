#include <stdio.h>
#include <stdlib.h>

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    int isCompleted;
    struct Process* next;
};

// Create a new process node
struct Process* createProcess(int id, int at, int bt) {
    struct Process* p = (struct Process*)malloc(sizeof(struct Process));
    p->id = id;
    p->arrivalTime = at;
    p->burstTime = bt;
    p->completionTime = 0;
    p->turnaroundTime = 0;
    p->waitingTime = 0;
    p->isCompleted = 0;
    p->next = NULL;
    return p;
}

// Append process to the end of the list
void append(struct Process** head, int id, int at, int bt) {
    struct Process* newNode = createProcess(id, at, bt);
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct Process* temp = *head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}

// Find the next process with shortest burst among arrived
struct Process* getNextProcess(struct Process* head, int currentTime) {
    struct Process* selected = NULL;
    int minBT = 9999;

    while (head != NULL) {
        if (!head->isCompleted && head->arrivalTime <= currentTime) {
            if (head->burstTime < minBT) {
                minBT = head->burstTime;
                selected = head;
            }
        }
        head = head->next;
    }
    return selected;
}

// Schedule processes
void schedule(struct Process* head, int total) {
    int currentTime = 0, completed = 0;

    while (completed < total) {
        struct Process* p = getNextProcess(head, currentTime);
        if (p == NULL) {
            currentTime++; // idle
        } else {
            p->completionTime = currentTime + p->burstTime;
            p->turnaroundTime = p->completionTime - p->arrivalTime;
            p->waitingTime = p->turnaroundTime - p->burstTime;
            p->isCompleted = 1;
            currentTime = p->completionTime;
            completed++;
        }
    }
}

// Display the result
void display(struct Process* head, int n) {
    float totalWT = 0, totalTAT = 0;
    printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");

    while (head != NULL) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", head->id, head->arrivalTime, head->burstTime,
               head->completionTime, head->turnaroundTime, head->waitingTime);
        totalWT += head->waitingTime;
        totalTAT += head->turnaroundTime;
        head = head->next;
    }

    printf("\nAverage Waiting Time: %.2f", totalWT / n);
    printf("\nAverage Turnaround Time: %.2f\n", totalTAT / n);
}

int main() {
    struct Process* head = NULL;
    int n, at, bt;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        printf("Enter Arrival Time and Burst Time for Process %d: ", i);
        scanf("%d %d", &at, &bt);
        append(&head, i, at, bt);
    }

    schedule(head, n);
    display(head, n);

    return 0;
}