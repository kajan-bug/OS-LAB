#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SEGSIZE 100

int main() {
    key_t key = ftok(".", 's');
    int shmid = shmget(key, SEGSIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    char *segptr = (char *)shmat(shmid, NULL, 0);
    if (segptr == (char *)-1) {
        perror("shmat");
        exit(1);
    }

    // Write to shared memory
    strcpy(segptr, "poooda......");
    printf("Data written to shared memory: %s\n", segptr);

    // Read from shared memory
    printf("Data read from shared memory: %s\n", segptr);

    // Detach and remove the shared memory
    shmdt(segptr);
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
    } else {
        printf("Shared memory removed successfully.\n");
    }

    return 0;
}
