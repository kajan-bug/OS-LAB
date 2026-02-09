#include <stdio.h>
#include <stdlib.h>

#define MAX 25

// Bubble Sort to sort blocks in ascending order
void bubbleSortAscending(int b[], int nb) {
    int i, j, temp;
    for (i = 0; i < nb - 1; i++) {
        for (j = 0; j < nb - i - 1; j++) {
            if (b[j] > b[j + 1]) { // Swap if out of order
                temp = b[j];
                b[j] = b[j + 1];
                b[j + 1] = temp;
            }
        }
    }
}

int main()
{
    int frag[MAX], b[MAX], f[MAX], i, j, nb, nf;
    static int bf[MAX], ff[MAX];

    printf("\n\tMemory Management Scheme - Best Fit (Sorted Blocks)");
    
    // Input number of blocks and files
    printf("\nEnter the number of blocks: ");
    scanf("%d", &nb);
    printf("Enter the number of files: ");
    scanf("%d", &nf);

    // Input block sizes
    printf("\nEnter the size of the blocks:\n");
    for (i = 0; i < nb; i++)
    {
        printf("Block %d: ", i + 1);
        scanf("%d", &b[i]);
        bf[i] = 0; // Initialize block allocation flag
    }

    // Input file sizes
    printf("\nEnter the size of the files:\n");
    for (i = 0; i < nf; i++)
    {
        printf("File %d: ", i + 1);
        scanf("%d", &f[i]);
        ff[i] = -1; // Initialize allocation tracking
    }

    // Sort block sizes in ascending order
    bubbleSortAscending(b, nb);

    printf("\nSorted block sizes (Ascending Order - Best Fit): ");
    for (i = 0; i < nb; i++) {
        printf("%d ", b[i]);
    }
    printf("\n");

    // First Fit Allocation on Sorted Blocks (Effectively Best Fit)
    for (i = 0; i < nf; i++)
    {
        for (j = 0; j < nb; j++)
        {
            if (!bf[j] && b[j] >= f[i]) // Check if block is free & fits
            {
                ff[i] = j;
                frag[i] = b[j] - f[i]; // Calculate fragmentation
                bf[j] = 1; // Mark block as allocated
                break; // Allocate only once (First Fit)
            }
        }
    }

    // Output Table
    printf("\nFile_no\tFile_size\tBlock_no\tBlock_size\tFragment");
    for (i = 0; i < nf; i++)
    {
        if (ff[i] != -1)
        {
            printf("\n%d\t\t%d\t\t%d\t\t%d\t\t%d", i + 1, f[i], ff[i] + 1, b[ff[i]], frag[i]);
        }
        else
        {
            printf("\n%d\t\t%d\t\tNot Allocated", i + 1, f[i]);
        }
    }

    printf("\n");
    return 0;
}
