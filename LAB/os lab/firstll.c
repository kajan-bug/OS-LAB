#include <stdio.h>
#include <stdlib.h>

struct Block {
    int id;
    int size;
    int isAllocated;
    struct Block* next;
};

struct File {
    int id;
    int size;
    int blockId;
    int fragmentation;
    struct File* next;
};

// Create a block node
struct Block* createBlock(int id, int size) {
    struct Block* b = (struct Block*)malloc(sizeof(struct Block));
    b->id = id;
    b->size = size;
    b->isAllocated = 0;
    b->next = NULL;
    return b;
}

// Create a file node
struct File* createFile(int id, int size) {
    struct File* f = (struct File*)malloc(sizeof(struct File));
    f->id = id;
    f->size = size;
    f->blockId = -1;
    f->fragmentation = -1;
    f->next = NULL;
    return f;
}

// Append to block list
void appendBlock(struct Block** head, int id, int size) {
    struct Block* newNode = createBlock(id, size);
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct Block* temp = *head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
}

// Append to file list
void appendFile(struct File** head, int id, int size) {
    struct File* newNode = createFile(id, size);
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct File* temp = *head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
}

// First Fit Allocation
void firstFit(struct File* files, struct Block* blocks) {
    struct File* f = files;
    while (f != NULL) {
        struct Block* b = blocks;
        while (b != NULL) {
            if (!b->isAllocated && b->size >= f->size) {
                f->blockId = b->id;
                f->fragmentation = b->size - f->size;
                b->isAllocated = 1;
                break;
            }
            b = b->next;
        }
        f = f->next;
    }
}

// Display Allocation Table
void display(struct File* files, struct Block* blocks) {
    printf("\nFile_No\tFile_Size\tBlock_No\tBlock_Size\tFragmentation\n");

    struct File* f = files;
    while (f != NULL) {
        if (f->blockId != -1) {
            struct Block* b = blocks;
            while (b != NULL && b->id != f->blockId) b = b->next;
            printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", f->id, f->size, f->blockId, b->size, f->fragmentation);
        } else {
            printf("%d\t\t%d\t\tNot Allocated\n", f->id, f->size);
        }
        f = f->next;
    }
}

int main() {
    struct Block* blockList = NULL;
    struct File* fileList = NULL;
    int nb, nf, size;

    printf("Enter number of memory blocks: ");
    scanf("%d", &nb);
    for (int i = 1; i <= nb; i++) {
        printf("Enter size of Block %d: ", i);
        scanf("%d", &size);
        appendBlock(&blockList, i, size);
    }

    printf("\nEnter number of files: ");
    scanf("%d", &nf);
    for (int i = 1; i <= nf; i++) {
        printf("Enter size of File %d: ", i);
        scanf("%d", &size);
        appendFile(&fileList, i, size);
    }

    firstFit(fileList, blockList);
    display(fileList, blockList);

    return 0;
}
