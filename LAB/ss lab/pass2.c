#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SYM  256
#define MAX_OPT  256

typedef struct { char name[32]; char addr[32]; } Sym;
typedef struct { char mne[32];  char opc[32];  } Opt;

static int is_number(const char *s) {
    if (!s || !*s) return 0;
    for (const char *p = s; *p; ++p) if (!isdigit((unsigned char)*p)) return 0;
    return 1;
}

int main(void) {
    FILE *fint = fopen("intermediate3.txt","r");
    FILE *fsym = fopen("symtab3.txt","r");
    FILE *flen = fopen("length3.txt","r");
    FILE *fopt = fopen("optab3.txt","r");

    if (!fint || !fsym || !flen || !fopt) {
        printf("Error opening files.\n");
        if (fint) fclose(fint);
        if (fsym) fclose(fsym);
        if (flen) fclose(flen);
        if (fopt) fclose(fopt);
        return 1;
    }

    // Load program length
    int progLen = 0;
    fscanf(flen, "%d", &progLen);
    fclose(flen);

    // Load SYMTAB (accept "LABEL ADDRESS" or "ADDRESS LABEL")
    Sym symtab[MAX_SYM]; int symcnt = 0;
    char a[64], b[64];
    while (fscanf(fsym, "%63s %63s", a, b) == 2 && symcnt < MAX_SYM) {
        if (is_number(a) && !is_number(b)) {
            // address first, then label
            strncpy(symtab[symcnt].addr, a, sizeof(symtab[symcnt].addr));
            strncpy(symtab[symcnt].name, b, sizeof(symtab[symcnt].name));
        } else {
            // label first, then address (Pass 1 default)
            strncpy(symtab[symcnt].name, a, sizeof(symtab[symcnt].name));
            strncpy(symtab[symcnt].addr, b, sizeof(symtab[symcnt].addr));
        }
        symtab[symcnt].name[31] = 0;
        symtab[symcnt].addr[31] = 0;
        symcnt++;
    }
    fclose(fsym);

    // Load OPTAB
    Opt optab[MAX_OPT]; int optcnt = 0;
    while (fscanf(fopt, "%31s %31s", optab[optcnt].mne, optab[optcnt].opc) == 2 && optcnt < MAX_OPT) {
        optcnt++;
    }
    fclose(fopt);

    // Helper lambdas (C99 style via inline functions would need compiler flags; keep simple)
    // Find opcode hex by mnemonic
    int find_opc(const char *mne, char *out) {
        for (int i = 0; i < optcnt; ++i) {
            if (strcmp(mne, optab[i].mne) == 0) { strcpy(out, optab[i].opc); return 1; }
        }
        return 0;
    }
    // Find symbol address string by label
    int find_addr(const char *label, char *out) {
        for (int i = 0; i < symcnt; ++i) {
            if (strcmp(label, symtab[i].name) == 0) { strcpy(out, symtab[i].addr); return 1; }
        }
        return 0;
    }

    // Read first line: PROG START STARTADDR
    char prog[32], opcode[32], operand[64];
    if (fscanf(fint, "%31s %31s %63s", prog, opcode, operand) != 3) {
        printf("Bad intermediate header line.\n");
        fclose(fint);
        return 1;
    }

    char start[32] = "0000";
    if (strcmp(opcode, "START") == 0) {
        strncpy(start, operand, sizeof(start)-1);
        start[sizeof(start)-1] = 0;
    }

    // Header
    printf("H^%s^%s^%d\n", prog, start, progLen);

    // First instruction line after START: LOCCTR  LABEL  OPCODE  OPERAND
    int locctr = 0;
    char label[32];
    if (fscanf(fint, "%d %31s %31s %63s", &locctr, label, opcode, operand) != 4) {
        // No body, just END?
        printf("T^00%s^\nE^00%s\n", start, start);
        fclose(fint);
        return 0;
    }

    // Text record start
    printf("T^00%s^", start);

    while (strcmp(opcode, "END") != 0) {
        // Try to match in OPTAB
        char opcHex[16];
        int isInstr = find_opc(opcode, opcHex);

        if (isInstr) {
            // Resolve operand address (if operand is a symbol)
            char addrStr[32] = "0000";
            if (strcmp(operand, "**") != 0 && strcmp(operand, "-") != 0) {
                char foundAddr[32];
                if (find_addr(operand, foundAddr)) {
                    strcpy(addrStr, foundAddr); // keep as decimal-string to match your format
                } else if (is_number(operand)) {
                    // e.g., immediate numeric operand (rare in basic SIC)—fall back to number
                    strncpy(addrStr, operand, sizeof(addrStr)-1);
                    addrStr[sizeof(addrStr)-1] = 0;
                }
            }
            // Print opcode + address (e.g., "00" + "1015" => 001015)
            printf("%s%s^", opcHex, addrStr);
        } else {
            // Not an instruction: handle directives
            if (strcmp(opcode, "WORD") == 0) {
                // Match your earlier style: "0000" + operand
                printf("0000%s^", operand);
            } else if (strcmp(opcode, "BYTE") == 0) {
                // BYTE C'..' => print hex ASCII; BYTE X'..' => print hex digits
                if (operand[0] == 'C' && operand[1] == '\'') {
                    for (int i = 2; operand[i] && operand[i] != '\''; ++i) {
                        printf("%02X", (unsigned char)operand[i]);
                    }
                    printf("^");
                } else if (operand[0] == 'X' && operand[1] == '\'') {
                    for (int i = 2; operand[i] && operand[i] != '\''; ++i) {
                        putchar(operand[i]);
                    }
                    printf("^");
                }
                // RESW/RESB: no object code
            }
        }

        // Next line
        if (fscanf(fint, "%d %31s %31s %63s", &locctr, label, opcode, operand) != 4) break;
    }

    // End record
    printf("\nE^00%s\n", start);

    fclose(fint);
    return 0;
}
