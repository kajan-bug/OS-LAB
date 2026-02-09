#include <stdio.h>
#include <stdlib.h>

void sort(int arr[], int n) {
    // Simple bubble sort
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }
        }
    }
}

int main() {
    int requests[100], n, head, size, total = 0;
    int direction; // 0 for left, 1 for right

    printf("Enter number of disk requests: ");
    scanf("%d", &n);

    printf("Enter the disk request sequence:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
    }

    printf("Enter the initial head position: ");
    scanf("%d", &head);

    printf("Enter the total disk size (number of cylinders): ");
    scanf("%d", &size);

    printf("Enter the direction (1 for high ->, 0 for low <-): ");
    scanf("%d", &direction);

    // Add head and end points to request array
    requests[n] = head;
    n++;

    // For C-SCAN, we need to add 0 and size-1
    requests[n++] = 0;
    requests[n++] = size - 1;

    sort(requests, n);

    // Find head index
    int index = 0;
    for (int i = 0; i < n; i++) {
        if (requests[i] == head) {
            index = i;
            break;
        }
    }

    printf("\nC-SCAN Disk Scheduling Order:\n");

    if (direction == 1) {
        // Move towards higher cylinder numbers
        for (int i = index; i < n; i++) {
            printf("%d ", requests[i]);
            total += abs(head - requests[i]);
            head = requests[i];
        }
        // Go from 0 again
        for (int i = 0; i < index; i++) {
            printf("%d ", requests[i]);
            total += abs(head - requests[i]);
            head = requests[i];
        }
    } else {
        // Move towards lower cylinder numbers
        for (int i = index; i >= 0; i--) {
            printf("%d ", requests[i]);
            total += abs(head - requests[i]);
            head = requests[i];
        }
        // Go to end and continue
        for (int i = n-1; i > index; i--) {
            printf("%d ", requests[i]);
            total += abs(head - requests[i]);
            head = requests[i];
        }
    }

    printf("\nTotal head movement = %d\n", total);
    return 0;
}
