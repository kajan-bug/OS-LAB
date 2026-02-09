#include <stdio.h>

int main() {
    int ref[50], frames[10], freq[10], time[10];
    int i, j, k, n, f, faults = 0, found, minFreq, oldestTime, replaceIndex;

    printf("LFU Page Replacement Algorithm (with FIFO tie-breaker)...\n");
    printf("Enter the number of pages: ");
    scanf("%d", &n);

    printf("Enter the reference string: ");
    for (i = 0; i < n; i++)
        scanf("%d", &ref[i]);

    printf("Enter the number of frames: ");
    scanf("%d", &f);

    // Initialize frames, frequency, and time
    for (i = 0; i < f; i++) {
        frames[i] = -1;
        freq[i] = 0;
        time[i] = 0;
    }

    printf("\nPage Replacement Process:\n");

    for (i = 0; i < n; i++) {
        found = 0;

        // Check if page already exists
        for (j = 0; j < f; j++) {
            if (frames[j] == ref[i]) {
                freq[j]++;          // increase usage frequency
                found = 1;
                printf("Page %d already in frame...\n", ref[i]);
                break;
            }
        }

        if (!found) {
            faults++;

            // Look for empty frame
            for (j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    frames[j] = ref[i];
                    freq[j] = 1;
                    time[j] = i;   // store arrival time
                    found = 1;
                    break;
                }
            }

            // No empty slot → need replacement
            if (!found) {
                minFreq = freq[0];
                oldestTime = time[0];
                replaceIndex = 0;

                // Find LFU + oldest (FIFO) if tie
                for (j = 1; j < f; j++) {
                    if (freq[j] < minFreq || 
                       (freq[j] == minFreq && time[j] < oldestTime)) {
                        minFreq = freq[j];
                        oldestTime = time[j];
                        replaceIndex = j;
                    }
                }

                // Replace
                frames[replaceIndex] = ref[i];
                freq[replaceIndex] = 1;
                time[replaceIndex] = i;
            }

            // Show the current frames
            for (j = 0; j < f; j++) {
                printf("Page %d: %d", j + 1, frames[j]);
                if (frames[j] == ref[i]) printf("*");
                printf(" (freq=%d)\n", freq[j]);
            }
            printf("\n");
        }
    }

    printf("Total number of page faults = %d\n", faults);
    return 0;
}
