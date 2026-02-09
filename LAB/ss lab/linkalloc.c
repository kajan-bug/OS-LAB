#include <stdio.h>
#include <stdlib.h>

struct block {
    int blocknumber;
    struct block *next;
};

int disk[100] = {0};   // 0 = free block, 1 = allocated block

struct block *createblock(int num) {
    struct block *newblock = (struct block *)malloc(sizeof(struct block));
    newblock->blocknumber = num;
    newblock->next = NULL;
    return newblock;
}

struct block *allocate_block(int start, int length) {
    struct block *head = NULL, *temp = NULL, *newblock;
    int i;

    // Check if blocks are free
    for(i = 0; i < length; i++) {
        if(disk[start + i] == 1) {
            printf("Error: Block %d already allocated. Allocation failed.\n", start + i);
            return NULL;
        }
    }

    // Allocate if free
    for(i = 0; i < length; i++) {
        newblock = createblock(start + i);
        disk[start + i] = 1;

        if(head == NULL) {
            head = newblock;
            temp = head;
        } else {
            temp->next = newblock;
            temp = newblock;
        }
    }

    return head;
}

void display(struct block *head) {
    struct block *temp = head;
    while(temp != NULL) {
        printf("Block %d -> ", temp->blocknumber);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int n, start, length;
    struct block *files[50];

    printf("Enter number of files: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        printf("\nFile %d\n", i + 1);

        printf("Enter starting block number: ");
        scanf("%d", &start);

        printf("Enter number of blocks: ");
        scanf("%d", &length);

        files[i] = allocate_block(start, length);

        if(files[i] != NULL) {
            printf("File %d allocated successfully.\n", i + 1);
        } else {
            printf("File %d allocation failed.\n", i + 1);
        }
    }

    printf("\nFinal File Allocations:\n");
    for(int i = 0; i < n; i++) {
        if(files[i] != NULL) {
            printf("File %d: ", i + 1);
            display(files[i]);
        }
    }

    return 0;
}
