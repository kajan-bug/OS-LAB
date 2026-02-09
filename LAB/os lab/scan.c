#include <stdio.h>
#include <stdlib.h>

void scan(int requests[], int n, int head, int direction, int size) {
    int seek = 0;
    int pos;

    // Sort the requests 
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (requests[j] > requests[j + 1]) {
                int temp = requests[j];
                requests[j] = requests[j + 1];
                requests[j + 1] = temp;
            }
        }
    }

    // Find the first req
    for (pos = 0; pos < n; pos++) {
        if (requests[pos] > head) {
            break;
        }
    }

    printf("Seek sequence: %d -> ", head);

    if (direction == 1) { // Moving right
        // Service requests to the right of the head
        for (int i = pos; i < n; i++) {
            seek += abs(head - requests[i]);
            head = requests[i];
            printf("%d -> ", head);
        }

        // Move to the end of the disk
        seek += abs((size - 1) - head);
        head = size - 1;
        printf("%d -> ", head);

        // Reverse direction: service requests to the left
        for (int i = pos - 1; i >= 0; i--) {
            seek += abs(head - requests[i]);
            head = requests[i];
            printf("%d", head);
            if (i != 0) printf(" -> ");
        }
    }

    else if (direction == -1) { // Moving left
        // Service requests to the left of the head
        for (int i = pos - 1; i >= 0; i--) {
            seek += abs(head - requests[i]);
            head = requests[i];
            printf("%d -> ", head);
        }

        // Move to the start of the disk
        seek += head;
        head = 0;
        printf("%d -> ", head);

        // Reverse direction: service remaining requests to the right
        for (int i = pos; i < n; i++) {
            seek += abs(head - requests[i]);
            head = requests[i];
            printf("%d", head);
            if (i != n - 1) printf(" -> ");
        }
    }

    printf("\nTotal seek time = %d\n", seek);
}

int main() {
    int requests[] = {82, 170, 43, 140, 24, 16, 90};
    int n = sizeof(requests) / sizeof(requests[0]);
    int head = 50;
    int direction = 1; // 1 = right/up, -1 = left/down
    int size = 200;

    printf("SCAN Disk Scheduling:\n");
    scan(requests, n, head, direction, size);

    return 0;
}
