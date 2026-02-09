#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Added for exit()

int main(void) // Use "int main(void)" instead of "void main()"
{
    FILE *myfile;
    int i = 0, j;
    char ch;
    char fn[30];         // To store the program name
    char stadd[15];      // To store the address/length string
    char textrec[80];    // To store one text record
    
    // 0 = Looking for 'H'
    // 1 = Reading Program Name (until '-')
    // 2 = Reading Address/Length (13 chars)
    // 3 = Looking for 'T' or 'E'
    int state = 0; 

    // Removed clrscr() - it is not standard C

    myfile = fopen("in.txt", "r");
    if (myfile == NULL) {
        puts("Cannot open the file");
        exit(1); // Use 1 to indicate an error
    }

    printf("--- Absolute Loader Output ---\n\n");

    // This single loop reads the entire file, character by character
    // and uses a 'state' to know what it's looking for.
    while ((ch = fgetc(myfile)) != EOF) 
    {
        switch (state) {
            case 0: // State 0: Looking for 'H'
                if (ch == 'H' || ch == 'h') {
                    i = 0; // Reset index for program name
                    state = 1; // Change state to "Read Program Name"
                }
                break;

            case 1: // State 1: Reading Program Name
                if (ch == '-') {
                    fn[i] = '\0'; // Null-terminate the program name string
                    i = 0; // Reset index for address
                    state = 2; // Change state to "Read Address"
                } else {
                    fn[i] = ch;
                    i++;
                }
                break;

            case 2: // State 2: Reading Address/Length string
                stadd[i] = ch;
                i++;
                if (i >= 13) { // Assuming 13 chars as in your original code
                    stadd[i] = '\0'; // Null-terminate the address string
                    
                    // --- Print Header Info (as in original code) ---
                    printf("Program Name: %s\n", fn);
                    printf("Starting Address: ");
                    for (j = 0; j <= 5; j++) {
                        printf("%c", stadd[j]);
                    }
                    printf("\nLength of Program: ");
                    for (j = 7; j <= 12; j++) {
                        printf("%c", stadd[j]);
                    }
                    printf("\n\n--- Object Code ---\n");
                    // --- End Printing ---
                    
                    state = 3; // Change state to "Look for Text/End"
                }
                break;

            case 3: // State 3: Looking for Text ('T') or End ('E')
                if (ch == 'T') {
                    // Found a text record, read 80 characters
                    for (i = 0; i < 80; i++) {
                        textrec[i] = fgetc(myfile);
                    }
                    // textrec[i] = '\0'; // Optional: null-terminate
                    
                    // Print the text record (as in original code)
                    // (Using 0-based indexing now: 0 to 79)
                    for (i = 0; i < 80; i++) {
                        // Original formatting: newline every 7 chars
                        if (i != 0 && (i % 7) == 0) {
                            printf("\n");
                        }
                        printf("%c", textrec[i]);
                    }
                    printf("\n"); // Add a newline after each record
                    
                    // Stay in state 3 to look for the next 'T' or 'E'
                } 
                else if (ch == 'E') {
                    printf("\n--- End of Program ---\n");
                    fclose(myfile);
                    
                    // Use getchar() to wait for a keypress (standard C)
                    printf("\nPress Enter to exit...");
                    getchar(); 
                    return 0; // End the program
                }
                break;
        }
    }

    // If we finished the file without an 'E' record
    printf("\n--- File ended unexpectedly (no 'E' record) ---\n");
    fclose(myfile);

    // Use getchar() to wait for a keypress (standard C)
    printf("\nPress Enter to exit...");
    getchar(); 
    return 0; // Use "return 0" in "int main()"
}
