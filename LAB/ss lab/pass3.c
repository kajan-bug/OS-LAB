#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    FILE *f_inter, *f_optab, *f_symtab, *f_output;
    int locctr, start_addr;
    char label[20], opcode[20], operand[20];
    char sym_label[20], sym_addr_str[20];
    char op_code[20], op_val[20];

    // Open necessary files
    f_inter = fopen("intermediate3.txt", "r");
    f_optab = fopen("optab3.txt", "r");
    f_symtab = fopen("symtab3.txt", "r");
    f_output = fopen("output3.txt", "w");

    // Read the first line from the intermediate file
    fscanf(f_inter, "%s\t%s\t%s", label, opcode, operand);

    // Handle the START directive
    if (strcmp(opcode, "START") == 0) {
        start_addr = atoi(operand);
        // Print the header or initial line to the output file
        fprintf(f_output, "H^%s^00%s^0000%d\n", label, operand, 0); // Placeholder length
        fscanf(f_inter, "%d\t%s\t%s\t%s", &locctr, label, opcode, operand);
    }

    // Process each line until the END directive is found
    while (strcmp(opcode, "END") != 0) {
        // Search for opcode in OPTAB
        rewind(f_optab);
        int op_found = 0;
        while (fscanf(f_optab, "%s\t%s", op_code, op_val) != EOF) {
            if (strcmp(opcode, op_code) == 0) {
                // Search for operand in SYMTAB
                rewind(f_symtab);
                int sym_found = 0;
                while (fscanf(f_symtab, "%s\t%s", sym_label, sym_addr_str) != EOF) {
                    if (strcmp(operand, sym_label) == 0) {
                        fprintf(f_output, "T^00%d^%s%s\n", locctr, op_val, sym_addr_str);
                        sym_found = 1;
                        break;
                    }
                }
                if (!sym_found) {
                     // Handle cases where operand is not in SYMTAB (e.g., for RSUB)
                     fprintf(f_output, "T^00%d^%s0000\n", locctr, op_val);
                }
                op_found = 1;
                break;
            }
        }

        // Handle WORD and BYTE directives
        if (strcmp(opcode, "WORD") == 0) {
            fprintf(f_output, "T^00%d^00000%s\n", locctr, operand);
        } else if (strcmp(opcode, "BYTE") == 0) {
            // Convert character constant to hex value for object code
            char hex_val[10] = "";
            for (int i = 2; i < strlen(operand) - 1; i++) { // Skip X' and '
                sprintf(hex_val + strlen(hex_val), "%02X", operand[i]);
            }
            fprintf(f_output, "T^00%d^%s\n", locctr, hex_val);
        }

        // Read the next line from the intermediate file
        fscanf(f_inter, "%d\t%s\t%s\t%s", &locctr, label, opcode, operand);
    }

    // Write the END record
    fprintf(f_output, "E^00%d\n", start_addr);
    
    printf("Pass 2 complete. Object code generated in output.txt.\n");

    // Close all files
    fclose(f_inter);
    fclose(f_optab);
    fclose(f_symtab);
    fclose(f_output);

    return 0;
}