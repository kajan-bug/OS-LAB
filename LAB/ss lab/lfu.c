#include <stdio.h>

#define MAX 50

typedef struct {
    int page;
    int freq;
    int age; 
} Frame;

int findPage(Frame frames[], int capacity, int page) {
    for (int i = 0; i < capacity; i++) {
        if (frames[i].page == page)
            return i;
    }
    return -1;
}

int findLFU(Frame frames[], int capacity) {
    int minFreq = frames[0].freq;
    int minIndex = 0;

    for (int i = 1; i < capacity; i++) {
        if (frames[i].freq < minFreq ||
            (frames[i].freq == minFreq && frames[i].age < frames[minIndex].age)) {
            minFreq = frames[i].freq;
            minIndex = i;
        }
    }
    return minIndex;
}

void printState(Frame frames[], int capacity) {
    printf("Frames: ");
    for (int i = 0; i < capacity; i++) {
        if (frames[i].page == -1)
            printf("[ ] ");
        else
            printf("[%d|%d] ", frames[i].page, frames[i].freq); 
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

    
    for (int i = 0; i < capacity; i++) {
        frames[i].page = -1;
        frames[i].freq = 0;
        frames[i].age = 0;
    }

    int time = 0, pageFaults = 0;

    printf("\n--- LFU Page Replacement ---\n");

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        time++;
        int index = findPage(frames, capacity, page);

        printf("Step %d - Page %d: ", i + 1, page);

        if (index != -1) {
            
            frames[index].freq++;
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
                frames[emptyIndex].freq = 1;
                frames[emptyIndex].age = time;
            } else {
                
                int replaceIndex = findLFU(frames, capacity);
                frames[replaceIndex].page = page;
                frames[replaceIndex].freq = 1;
                frames[replaceIndex].age = time;
            }
            printf("(Fault)\n");
        }

        printState(frames, capacity);
    }

    printf("\nTotal Page Faults = %d\n", pageFaults);
    return 0;
}
