#include <stdio.h>

// Define a struct to hold all information for a single memory frame
typedef struct {
    int page;
    int last_used;
} Frame;

int main() {
    int ref[50];
    Frame memory_frames[10]; // A single array of structs
    int i, j, k, n, f, faults = 0, found, least_index;

    printf("LRU Page Replacement Algorithm (Using Structs)...\n");
    printf("Enter the number of pages: ");
    scanf("%d", &n);

    printf("Enter the reference string: ");
    for (i = 0; i < n; i++)
        scanf("%d", &ref[i]);

    printf("Enter the number of frames: ");
    scanf("%d", &f);

    // Initialize the array of Frame structs
    for (i = 0; i < f; i++) {
        memory_frames[i].page = -1; // -1 indicates an empty frame
        memory_frames[i].last_used = 0;
    }

    printf("\nPage Replacement Process:\n");

    for (i = 0; i < n; i++) {
        found = 0;

        // Check if page is already in a frame (Page Hit)
        for (j = 0; j < f; j++) {
            if (memory_frames[j].page == ref[i]) {
                found = 1;
                memory_frames[j].last_used = i + 1; // Update last used time
                printf("Page %d found in frame %d (Hit)\n", ref[i], j);
                break;
            }
        }

        // If not found, it's a Page Fault
        if (!found) {
            faults++;
            printf("Page %d not found (Fault) -> ", ref[i]);

            // First, try to find an empty frame
            int empty_found = 0;
            for (j = 0; j < f; j++) {
                if (memory_frames[j].page == -1) {
                    memory_frames[j].page = ref[i];
                    memory_frames[j].last_used = i + 1;
                    empty_found = 1;
                    printf("Placed in empty frame %d\n", j);
                    break;
                }
            }

            // If no empty frame, find the least recently used (LRU) frame to replace
            if (!empty_found) {
                least_index = 0;
                for (j = 1; j < f; j++) {
                    // Find the frame with the smallest 'last_used' timestamp
                    if (memory_frames[j].last_used < memory_frames[least_index].last_used) {
                        least_index = j;
                    }
                }
                
                printf("Replacing page %d in frame %d\n", memory_frames[least_index].page, least_index);
                // Replace the LRU page
                memory_frames[least_index].page = ref[i];
                memory_frames[least_index].last_used = i + 1;
            }

            // Print the current state of all frames
            printf("Current Frames: ");
            for (j = 0; j < f; j++) {
                if(memory_frames[j].page != -1)
                    printf("[%d] ", memory_frames[j].page);
                else
                    printf("[ ] ");
            }
            printf("\n\n");
        }
    }

    printf("Total number of page faults = %d\n", faults);
    return 0;
}
