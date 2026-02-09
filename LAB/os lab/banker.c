#include <stdio.h>

#define MAX_PROCESSES 5
#define MAX_RESOURCES 3

void calculateNeed(int need[MAX_PROCESSES][MAX_RESOURCES], int max[MAX_PROCESSES][MAX_RESOURCES], int alloc[MAX_PROCESSES][MAX_RESOURCES], int n, int m) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
}

int isSafe(int processes[], int avail[], int max[][MAX_RESOURCES], int alloc[][MAX_RESOURCES], int n, int m) {
    int need[MAX_PROCESSES][MAX_RESOURCES];
    calculateNeed(need, max, alloc, n, m);

    printf("\nNeed matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }

    int work[MAX_RESOURCES];
    for (int i = 0; i < m; i++)
        work[i] = avail[i];

    int finish[MAX_PROCESSES] = {0};
    int safeSeq[MAX_PROCESSES];
    int count = 0;

    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int j;
                for (j = 0; j < m; j++)
                    if (need[i][j] > work[j])
                        break;

                if (j == m) {
                    for (int k = 0; k < m; k++)
                        work[k] += alloc[i][k];

                    safeSeq[count++] = processes[i];
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (!found) {
            printf("\nSystem is not in a safe state!\n");
            return 0;
        }
    }

    printf("\nSystem is in a safe state.\nSafe sequence: ");
    for (int i = 0; i < n; i++)
        printf("%d ", safeSeq[i]);
    printf("\n");

    return 1;
}

int main() {
    int n, m;

    printf("Enter number of processes and resources: ");
    scanf("%d %d", &n, &m);

    if (n > MAX_PROCESSES || m > MAX_RESOURCES) {
        printf("Error: Exceeds max limits (Processes: %d, Resources: %d)\n", MAX_PROCESSES, MAX_RESOURCES);
        return 1;
    }

    int processes[MAX_PROCESSES], avail[MAX_RESOURCES];
    int max[MAX_PROCESSES][MAX_RESOURCES];
    int alloc[MAX_PROCESSES][MAX_RESOURCES];

    printf("Enter process IDs: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &processes[i]);

    printf("Enter available resources: ");
    for (int i = 0; i < m; i++)
        scanf("%d", &avail[i]);

    printf("Enter max resources for each process (row-wise):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    printf("Enter allocated resources for each process (row-wise):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    isSafe(processes, avail, max, alloc, n, m);

    return 0;
}
