#include <stdio.h>
#include <stdlib.h>

int main() {
    int i = 0, j = 0, k = 0, i1 = 0, m, n, rs[30], flag = 1, p[30];

    system("clear"); // works in Linux; remove or use system("cls") in Windows
    printf("FIFO Page Replacement Algorithm...\n");

    // Input number of frames
    printf("Enter the number of frames: ");
    scanf("%d", &n);

    // Input the reference string
    printf("Enter the reference string (end with 0):\n");
    while (1) {
        scanf("%d", &rs[i]);
        if (rs[i] == 0)
            break;
        i++;
    }

    m = i; // number of page references

    // Initialize frame pages
    for (j = 0; j < n; j++)
        p[j] = -1; // use -1 to indicate empty slots

    // FIFO algorithm
    for (i = 0; i < m; i++) {
        flag = 1;
        
        // Check if page is already in memory
        for (j = 0; j < n; j++) {
            if (p[j] == rs[i]) {
                printf("Page %d already in frame...\n", rs[i]);
                flag = 0;
                break;
            }
        }

        // Page fault
        if (flag == 1) {
            p[i1] = rs[i]; // replace the oldest page
            i1 = (i1 + 1) % n; // circular index
            k++; // page fault count

            // Print frame content
            printf("After inserting page %d:\n", rs[i]);
            for (j = 0; j < n; j++) {
                printf("  Frame %d: %d", j + 1, p[j]);
                if (p[j] == rs[i])
                    printf(" *"); // mark newly inserted
                printf("\n");
            }
            printf("\n");
        }
    }

    printf("Total number of page faults = %d\n", k);
    return 0;
}
