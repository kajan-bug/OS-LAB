#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(void) { // Use int main(void) instead of void main()
    FILE *inputFile, *nametableFile, *deftableFile, *argtableFile, *outputFile;
    int length, i, position;
    char argument[20], mnemonic[20], operand[20], label[20], macroName[20], macroMnemonic[20], macroOperand[20], position1[10], position2[10];

    inputFile = fopen("macro-input.txt", "r");
    nametableFile = fopen("namtab.txt", "w+");
    deftableFile = fopen("deftab.txt", "w+");
    argtableFile = fopen("argtab.txt", "w+");
    outputFile = fopen("op.txt", "w"); // "w" is sufficient

    if (inputFile == NULL || nametableFile == NULL || deftableFile == NULL || argtableFile == NULL || outputFile == NULL) {
        printf("Error opening files!\n");
        return 1;
    }

    fscanf(inputFile, "%s%s%s", label, mnemonic, operand);

    while (strcmp(mnemonic, "END") != 0) {
        if (strcmp(mnemonic, "MACRO") == 0) {
            fprintf(nametableFile, "%s\n", label);
            fprintf(deftableFile, "%s\t%s\n", label, operand);

            position = 1; // Reset position for each new macro
            fscanf(inputFile, "%s%s%s", label, mnemonic, operand);

            while (strcmp(mnemonic, "MEND") != 0) {
                if (operand[0] == '&') {
                    sprintf(position1, "%d", position);
                    strcpy(position2, "?");
                    strcpy(operand, strcat(position2, position1));
                    position++;
                }
                fprintf(deftableFile, "%s\t%s\n", mnemonic, operand);
                fscanf(inputFile, "%s%s%s", label, mnemonic, operand);
            }
            fprintf(deftableFile, "%s\t-\n", mnemonic); // Write MEND with a placeholder
        } else {
            // Not a macro definition, check if it's a macro call
            int found = 0;
            rewind(nametableFile); // ***This was already changed***

            while (fscanf(nametableFile, "%s", macroName) != EOF) {
                if (strcmp(mnemonic, macroName) == 0) {
                    found = 1;
                    length = strlen(operand);

                    // Clear and write to argtab
                    rewind(argtableFile); // ***REPLACED fseek(argtableFile, SEEK_SET, 0);***
                    for (i = 0; i < length; i++) {
                        if (operand[i] != ',')
                            fprintf(argtableFile, "%c", operand[i]);
                        else
                            fprintf(argtableFile, "\n");
                    }
                    fprintf(argtableFile, "\n"); // Add final newline

                    // --- Start Expansion ---
                    rewind(deftableFile); // ***REPLACED fseek(deftableFile, SEEK_SET, 0);***
                    rewind(argtableFile); // ***REPLACED fseek(argtableFile, SEEK_SET, 0);***

                    // Read macro prototype
                    fscanf(deftableFile, "%s%s", macroMnemonic, macroOperand); 
                    
                    // Write commented macro call to output
                    fprintf(outputFile, ".\t%s\t%s\n", mnemonic, operand); 

                    // Read first line of macro body
                    fscanf(deftableFile, "%s%s", macroMnemonic, macroOperand); 

                    while (strcmp(macroMnemonic, "MEND") != 0) {
                        
                        // ***FIX 1: Check macroOperand, not operand***
                        if ((macroOperand[0] == '?')) { 
                            fscanf(argtableFile, "%s", argument);
                            fprintf(outputFile, "-\t%s\t%s\n", macroMnemonic, argument);
                        } else {
                            fprintf(outputFile, "-\t%s\t%s\n", macroMnemonic, macroOperand);
                        }
                        fscanf(deftableFile, "%s%s", macroMnemonic, macroOperand);
                    }
                    break; // Macro found and expanded, stop searching namtab
                }
            }

            if (found == 0) {
                // Not a macro definition or call, just copy the line
                fprintf(outputFile, "%s\t%s\t%s\n", label, mnemonic, operand);
            }
        }
        fscanf(inputFile, "%s%s%s", label, mnemonic, operand);
    }

    // Write the END line
    fprintf(outputFile, "%s\t%s\t%s\n", label, mnemonic, operand);

    fclose(inputFile);
    fclose(nametableFile);
    fclose(deftableFile);
    fclose(argtableFile);
    fclose(outputFile);

    printf("Successfully processed the input file!\n");
    return 0;
}
