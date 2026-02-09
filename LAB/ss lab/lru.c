#include <stdio.h>

#define MAX 50

typedef struct {
    int page;
    int age;
} Frame;

// Check if a page already exists in frames
int findPage(Frame frames[], int capacity, int page) {
    for (int i = 0; i < capacity; i++) {
        if (frames[i].page == page)
            return i;
    }
    return -1;
}

// Find the Least Recently Used frame
int findLRU(Frame frames[], int capacity) {
    int minAge = frames[0].age;
    int minIndex = 0;

    for (int i = 1; i < capacity; i++) {
        if (frames[i].age < minAge) {
            minAge = frames[i].age;
            minIndex = i;
        }
    }
    return minIndex;
}

// Print the frame state
void printState(Frame frames[], int capacity) {
    printf("Frames: ");
    for (int i = 0; i < capacity; i++) {
        if (frames[i].page == -1)
            printf("[ ] ");
        else
            printf("[%d] ", frames[i].page);
    }
    printf("\n");
}

int main() {
    int n, capacity;
    int pages[MAX];
    
    printf("Enter number of page references: ");
    scanf("%d", &n);

    printf("Enter the page reference string:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &capacity);

    Frame frames[capacity];

    // Initialization
    for (int i = 0; i < capacity; i++) {
        frames[i].page = -1;
        frames[i].age = 0;
    }

    int time = 0, pageFaults = 0;

    printf("\n--- LRU Page Replacement ---\n");

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        time++;

        int index = findPage(frames, capacity, page);
        printf("Step %d - Page %d: ", i + 1, page);

        if (index != -1) {
            frames[index].age = time;  
            printf("(Hit)\n");
        } else {
            pageFaults++;

            int emptyIndex = -1;
            for (int j = 0; j < capacity; j++) {
                if (frames[j].page == -1) {
                    emptyIndex = j;
                    break;
                }
            }

            if (emptyIndex != -1) {
                frames[emptyIndex].page = page;
                frames[emptyIndex].age = time;
            } else {
                int replaceIndex = findLRU(frames, capacity);
                frames[replaceIndex].page = page;
                frames[replaceIndex].age = time;
            }
            printf("(Fault)\n");
        }
        printState(frames, capacity);
    }

    printf("\nTotal Page Faults = %d\n", pageFaults);
    return 0;
}
