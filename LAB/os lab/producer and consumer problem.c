#include <stdio.h>
#include <stdlib.h> // Required for exit()

int mutex = 1, full = 0, empty = 3, x = 0; // Global variables

// Function declarations
void producer();
void consumer();
int wait(int);
int signal(int);

int main() {
    int n;
    printf("\n1. PRODUCER\n2. CONSUMER\n3. EXIT\n");

    while (1) {
        printf("\nENTER YOUR CHOICE: ");
        scanf("%d", &n);

        switch (n) {
            case 1:
                if ((mutex == 1) && (empty != 0))
                    producer();
                else
                    printf("BUFFER IS FULL\n");
                break;

            case 2:
                if ((mutex == 1) && (full != 0))
                    consumer();
                else
                    printf("BUFFER IS EMPTY\n");
                break;

            case 3:
                exit(0); // Exit program
                break;

            default:
                printf("INVALID CHOICE! Please enter 1, 2, or 3.\n");
        }
    }
    return 0;
}

// Semaphore wait function
int wait(int s) {
    return (--s);
}

// Semaphore signal function
int signal(int s) {
    return (++s);
}

// Producer function
void producer() {
    mutex = wait(mutex);
    full = signal(full);
    empty = wait(empty);
    x++; // Produce item
    printf("\nProducer produces item %d\n", x);
    mutex = signal(mutex);
}

// Consumer function
void consumer() {
    mutex = wait(mutex);
    full = wait(full);
    empty = signal(empty);
    printf("\nConsumer consumes item %d\n", x);
    x--; // Consume item
    mutex = signal(mutex);
}
