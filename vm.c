#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define OPCODE_ERROR 44444

int PC = 0;
unsigned int memory[65536];

typedef struct {
    int n_istruzione;
    char istruzione[256];
} decoder;

decoder createDecoder(int n_is, char is[256]) {
    decoder new_dec;
    new_dec.n_istruzione = n_is;;
    strcpy(new_dec.istruzione, is);
    return new_dec;
}

decoder decoders[65536];

int interpreter(char values[], decoder decoders[], int length_decoders) {
    int val_dec = 0;
    bool exist = false;
    long ind = 0;
    
    for (int i = 0; i < length_decoders; i++) {
        if (strcmp(values, decoders[i].istruzione) == 0) {
            val_dec = decoders[i].n_istruzione;
            exist = true;
        }
    }

    if (exist == true) {
        return val_dec;
    } else {
        char *end;
        long v = strtol(values, &end, 10);

        if (*end == '\0') {
            return (int)v;
        } else {
            return 44444;
        }
    }
}

int main() {
    int tot_decoders = 18;
    decoder ADD = createDecoder(65535, "ADD");
    decoders[0] = ADD;
    decoder SUB = createDecoder(65534, "SUB");
    decoders[1] = SUB;
    decoder MUL = createDecoder(65533, "MUL");
    decoders[2] = MUL;
    decoder DIV = createDecoder(65532, "DIV");
    decoders[3] = DIV;
    decoder HALT = createDecoder(55555, "HALT");
    decoders[4] = HALT;
    decoder PRINT = createDecoder(65531, "PRINT");
    decoders[5] = PRINT;
    decoder DUP = createDecoder(65530, "DUP");
    decoders[6] = DUP;
    decoder SWAP = createDecoder(65529, "SWAP");
    decoders[7] = SWAP;
    decoder POP = createDecoder(65528, "POP");
    decoders[8] = POP;
    decoder NEG = createDecoder(65527, "NEG");
    decoders[9] = NEG;
    decoder OVER = createDecoder(65526, "OVER");
    decoders[10] = OVER;
    decoder ROT = createDecoder(65525, "ROT");
    decoders[11] = ROT;
    decoder SQRT = createDecoder(65524, "SQRT");
    decoders[12] = SQRT;
    decoder MAX = createDecoder(65523, "MAX");
    decoders[13] = MAX;
    decoder DUP2 = createDecoder(65522, "DUP2");
    decoders[14] = DUP2;
    decoder JMP = createDecoder(65521, "JMP");
    decoders[15] = JMP;
    decoder JZ = createDecoder(65520, "JZ");
    decoders[16] = JZ;
    decoder JNZ = createDecoder(65519, "JNZ");
    decoders[17] = JNZ;

    char *actions_memory[] = {
        "5",
        "3", 
        "DUP",
        "ADD", 
        "PRINT", 
        "2", 
        "3", 
        "SUB", 
        "PRINT", 
        "SWAP", 
        "PRINT", 
        "POP", 
        "PRINT", 
        "POP", 
        "PRINT",
        "NEG",
        "PRINT",
        "2000",
        "234",
        "432",
        "OVER",
        "PRINT",
        "ROT",
        "PRINT",
        "SQRT",
        "PRINT",
        "MAX",
        "PRINT",
        "DUP2",
        "PRINT",
        "JMP 33",
        "13",
        "HALT"
    };

    int length_am = sizeof(actions_memory) / sizeof(actions_memory[0]);

    for (int i = 0; i < length_am; i++) {
        if (strncmp(actions_memory[i], "JMP ", 4) == 0) {
            char *indirizzo_str = actions_memory[i] + 4;
            int indirizzo = atoi(indirizzo_str);
            memory[i] = 65521;
            memory[i+1] = indirizzo;
            i++;
        } else if (strncmp(actions_memory[i], "JZ ", 3) == 0) {
            char *indirizzo_str = actions_memory[i] + 3;
            int indirizzo = atoi(indirizzo_str);
            memory[i] = 65520;
            memory[i+1] = indirizzo;
            i++;
        } else if (strncmp(actions_memory[i], "JNZ ", 4) == 0) {
            char *indirizzo_str = actions_memory[i] + 4;
            int indirizzo = atoi(indirizzo_str);
            memory[i] = 65519;
            memory[i+1] = indirizzo;
            i++;
        } else {
            int decoder_value = interpreter(actions_memory[i], decoders, tot_decoders);
            if (decoder_value == OPCODE_ERROR) {
                printf("Errore: OPCODE sconosciuto - %s", actions_memory[i]); 
                exit(1);
            } else {
                memory[i] = decoder_value;
            }
        }
    }

    int length_memory = sizeof(memory) / sizeof(memory[0]);
    int stack[65536];
    int c_stack = 0;
    int result = 0;

    while (PC < length_memory) {
        switch (memory[PC]) {
            case 44444:
                PC = length_memory;
                break;
            case 55555:
                PC = length_memory;
                break;
            case 65535:
                if (c_stack >= 2) {
                    result = stack[c_stack-1] + stack[c_stack-2];
                    stack[c_stack - 2] = result;
                    c_stack--;
                } else {
                    printf("Mi dispiace ma lo stack non ha abbastanza valori!");
                }
                break;
            case 65534:
                if (c_stack >= 2) {
                    result = stack[c_stack-2] - stack[c_stack-1];
                    stack[c_stack - 2] = result;
                    c_stack--;
                } else {
                    printf("Mi dispiace ma lo stack non ha abbastanza valori!");
                }
                break;
            case 65533:
                if (c_stack >= 2) {
                    result = stack[c_stack-1] * stack[c_stack-2];
                    stack[c_stack - 2] = result;
                    c_stack--;
                } else {
                    printf("Mi dispiace ma lo stack non ha abbastanza valori!");
                }
                break;
            case 65532:
                if (c_stack >= 2) {
                    if (stack[c_stack - 1] != 0) {
                        result = stack[c_stack-2] / stack[c_stack-1];
                        stack[c_stack - 2] = result;
                        c_stack--;
                    } else {
                        printf("Errore: impossibile dividere per zero!");
                        exit(1);
                    }
                } else {
                    printf("Mi dispiace ma lo stack non ha abbastanza valori!");
                }
                break;
            case 65531:
                if (c_stack >= 1) {
                    printf("The top of the stack: %d\n", stack[c_stack-1]);
                } else {
                    printf("Errore: lo stack è ancora vuoto!\n");
                    exit(1);
                }
                break;
            case 65530:
                if (c_stack >= 1) {
                    int last_n = stack[c_stack - 1];
                    stack[c_stack] = last_n;
                    c_stack++;
                } else {
                    printf("Errore: stack ancora vuoto!\n");
                    exit(1);
                }
                break;
            case 65529:
                if (c_stack >= 2) {
                    int last_value = stack[c_stack - 1];
                    int two_last_value = stack[c_stack - 2];
                    stack[c_stack - 2] = last_value;
                    stack[c_stack - 1] = two_last_value;
                } else {
                    printf("Errore: troppi pochi elementi nello stack!\n");
                    exit(1);
                }
                break;
            case 65528:
                if (c_stack >= 1) {
                    c_stack--;
                    stack[c_stack] = 0;
                } else {
                    printf("ERRORE: Non ci sono abbastanza elementi nello stack!\n");
                    exit(1);
                }
                break;
            case 65527:
                if (c_stack >= 1) {
                    int value = stack[c_stack - 1] * -1;
                    stack[c_stack - 1] = value;
                }  else {
                    printf("ERRORE: Non ci sono abbastanza elementi nello stack!\n");
                    exit(1);
                }
                break;
            case 65526:
                if (c_stack >= 2) {
                    int last_value = stack[c_stack - 2];
                    stack[c_stack] = last_value;
                    c_stack++;
                }  else {
                    printf("ERRORE: Non ci sono abbastanza elementi nello stack!\n");
                    exit(1);
                }
                break;
            case 65525:
                if (c_stack >= 3) {
                    int third_value = stack[c_stack - 3];
                    int first_value = stack[c_stack - 1];
                    stack[c_stack - 3] = first_value;
                    stack[c_stack - 1] = third_value;
                }  else {
                    printf("ERRORE: Non ci sono abbastanza elementi nello stack!\n");
                    exit(1);
                }
                break;
            case 65524:
                if (c_stack >= 1) {
                    int last_value = sqrt(stack[c_stack - 1]);
                    stack[c_stack - 1] = last_value;
                }  else {
                    printf("ERRORE: Non ci sono abbastanza elementi nello stack!\n");
                    exit(1);
                }
                break;
            case 65523:
                if (c_stack >= 2) {
                    int last_value = stack[c_stack - 1];
                    int pen_value = stack[c_stack - 2];
                    if (last_value > pen_value) {
                        stack[c_stack - 1] = last_value;
                    } else if (last_value < pen_value) {
                        stack[c_stack - 1] = pen_value;
                    } else {
                        stack[c_stack - 1] = last_value;
                    }
                }  else {
                    printf("ERRORE: Non ci sono abbastanza elementi nello stack!\n");
                    exit(1);
                }
                break;
            case 65522:
                if (c_stack >= 2) {
                    int last_value = stack[c_stack - 1];
                    int pen_value = stack[c_stack - 2];
                    stack[c_stack] = pen_value;
                    c_stack++;
                    stack[c_stack] = last_value;
                    c_stack++;
                }  else {
                    printf("ERRORE: Non ci sono abbastanza elementi nello stack!\n");
                    exit(1);
                }
                break;
            case 65521:
                PC = memory[PC + 1];
                continue;
            case 65520: 
                if (c_stack >= 1 && stack[c_stack - 1] == 0) {
                    c_stack--;
                    PC = memory[PC + 1];
                    continue;
                }
                c_stack--;
                break;
            case 65519:
                if (c_stack >= 1 && stack[c_stack - 1] != 0) {
                    c_stack--;
                    PC = memory[PC + 1];
                    continue;
                }
                c_stack--;
                break;
            default:
                stack[c_stack] = memory[PC];
                c_stack++;
                break;
        }
        PC++;
    }

    return 0;
}