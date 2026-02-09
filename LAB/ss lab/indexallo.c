#include <stdio.h>

int disk[100] = {0};  // 0 = free, 1 = allocated

void allocateIndexedFile(int indexBlock, int blocks[], int length) {

    if(disk[indexBlock] == 1) {
        printf("Index Block %d is already allocated! File allocation failed.\n", indexBlock);
        return;
    }

    int i;
    // Check data blocks availability
    for(i = 0; i < length; i++) {
        if(disk[blocks[i]] == 1) {
            printf("Block %d already allocated. File allocation failed.\n", blocks[i]);
            return;
        }
    }

    // Allocate index block
    disk[indexBlock] = 1;

    // Allocate data blocks
    for(i = 0; i < length; i++) {
        disk[blocks[i]] = 1;
    }

    // Display details
    printf("\nFile Allocated Successfully.\n");
    printf("Index Block: %d\n", indexBlock);
    printf("Data Blocks: ");
    for(i = 0; i < length; i++) {
        printf("%d ", blocks[i]);
    }
    printf("\nFile Accessed via Index Block %d\n", indexBlock);
}

int main() {
    int fileCount, length, indexBlock;

    printf("Enter number of files: ");
    scanf("%d", &fileCount);

    for(int i = 0; i < fileCount; i++) {
        printf("\nFile %d\n", i + 1);

        printf("Enter index block number: ");
        scanf("%d", &indexBlock);

        printf("Enter number of data blocks: ");
        scanf("%d", &length);

        int blocks[length];
        printf("Enter block numbers: ");
        for(int j = 0; j < length; j++) {
            scanf("%d", &blocks[j]);
        }

        allocateIndexedFile(indexBlock, blocks, length);
    }

    return 0;
}
