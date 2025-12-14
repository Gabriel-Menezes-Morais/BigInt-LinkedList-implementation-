#include <stdio.h>
#include <stdlib.h>
#include "BigInt.h"

typedef struct node {
    char digit;       // "Data" alterado para "digit" para clareza
    struct node *next;
} Node;

struct bigint {
    Node *head;
    int size;
    char sign;        // "sinal" padronizado para "sign"
};

// Cria um BigInt a partir de uma string de números
BigInt *createdBigInt(char **strNum, int len) {
    BigInt *newBigInt = malloc(sizeof(BigInt));
    if (!newBigInt) {
        fprintf(stderr, "fail to alocate memory");
        exit(EXIT_FAILURE);
    }
    
    newBigInt->size = 0;
    newBigInt->head = NULL;
    
    // Flag controla os zeros à esquerda:
    // 0: início, 1: encontrou zero à esquerda, 2: encontrou dígito válido
    int flag = 0;
    int pos = 0;

    if ((**strNum) == '-') {
        newBigInt->sign = '-';
        (*strNum)++; // Avança o ponteiro da string original
        for (int i = 0; i < (len - 1); i++) {
            insert_node(newBigInt, pos, (**strNum), &flag);
            
            // Só avança a posição se o dígito foi efetivamente inserido (não era zero à esquerda)
            if (flag != 1) { 
                pos++;
            }
            (*strNum)++;
        }
    } else {
        newBigInt->sign = '+';
        for (int i = 0; i < len; i++) {
            insert_node(newBigInt, pos, (**strNum), &flag);
            
            if (flag != 1) {
                pos++;
            }
            (*strNum)++;
        }
    }
    return newBigInt;
}

// Insere um dígito na lista encadeada na posição especificada
int insert_node(BigInt *bInt, int pos, char digitChar, int *flag) {
    // Lógica para ignorar zeros à esquerda
    // Se o valor é '0' e a flag não é 2 (ainda não começamos a processar números válidos), ignoramos.
    if (digitChar == '0' && *flag != 2) {
        *flag = 1;
        return 0;
    } else {
        if (!bInt) {
            fprintf(stderr, "this array havent been alocated");
            return -1;
        }

        if (pos < 0 || pos > bInt->size) {
            fprintf(stderr, "invalid position");
            return 0;
        }

        Node *newNode = malloc(sizeof(Node));
        if (!newNode) {
            fprintf(stderr, "fail to alocate memory");
            exit(EXIT_FAILURE); 
        }
        newNode->digit = digitChar;
        newNode->next = NULL;

        // Inserção no início (Head)
        if (pos == 0) {
            newNode->next = bInt->head;
            bInt->head = newNode;
        } else {
            // Navega até a posição de inserção
            Node *current = bInt->head;
            for (int i = 0; i < pos - 1; i++) {
                current = current->next;
            }

            newNode->next = current->next;
            current->next = newNode;
        }
        (bInt->size)++;
        *flag = 2; // Marca que já processamos dígitos significativos (não há mais zeros à esquerda ignoráveis)
        return 1; 
    }
}

void print(BigInt *bInt) {
    if (!bInt) {
        fprintf(stderr, "this array havent been alocated");
        return;        
    }
    Node *current = bInt->head;

    if (bInt->sign == '-') {
        printf("-");
    }
    
    while (current != NULL) {
        printf("%c", current->digit);
        current = current->next;
    }
}

// Soma dois BigInts
// Nota: A lógica simula a soma manual escolar (da direita para a esquerda).
// Como é uma lista simplesmente encadeada, o código percorre a lista repetidamente até o "fim atual" (boundary).
BigInt *BigInt_sum(BigInt *op1, BigInt *op2) {
    
    // Se os sinais forem iguais (ambos + ou ambos -), soma-se os módulos e mantém o sinal.
    if ((op1->sign == '-' && op2->sign == '-') || (op1->sign == '+' && op2->sign == '+')) {
        Node *boundaryLeft = NULL;  // Marca o limite já processado da lista op1
        Node *boundaryRight = NULL; // Marca o limite já processado da lista op2
        int pos = 0;

        int size_max, size_min, isOp2Larger;
        int carry = 0; // "Vai um" (antigo nwr)

        if (op1->size > op2->size) {
            size_max = op1->size;
            size_min = op2->size;
            isOp2Larger = 0;
        } else {
            size_max = op2->size;
            size_min = op1->size;
            isOp2Larger = 1;
        }

        // Buffer para armazenar o resultado invertido temporariamente
        char *resultStr = malloc(sizeof(char) * (size_max + 2));
        char *ptrToFree = resultStr; 

        for (int i = 0; i < size_max; i++) {
            Node *scannerLeft = op1->head;
            Node *scannerRight = op2->head;

            if (i < size_min) {
                // Avança scannerLeft até o nó imediatamente anterior ao boundaryLeft (último não processado)
                while (scannerLeft->next != boundaryLeft) {
                    scannerLeft = scannerLeft->next;
                }
                // Avança scannerRight até o nó imediatamente anterior ao boundaryRight
                while (scannerRight->next != boundaryRight) {
                    scannerRight = scannerRight->next;
                }
                
                // Atualiza os limites para a próxima iteração
                boundaryLeft = scannerLeft;
                boundaryRight = scannerRight; 

                // Realiza a soma do dígito atual + carry
                int digitSum = ((scannerLeft->digit - '0') + (scannerRight->digit - '0') + carry);
                int resultDigit = digitSum % 10;
                
                resultStr[pos] = resultDigit + '0';
                pos++;

                // Calcula o novo carry (vai um)
                carry = (digitSum / 10 == 0) ? 0 : 1;

            } else {
                // Processa o restante do número maior quando o menor acabou
                if (isOp2Larger == 0) { // op1 é maior
                    Node *scannerLeft = op1->head;
                    while (scannerLeft->next != boundaryLeft) {
                        scannerLeft = scannerLeft->next;
                    }
                    boundaryLeft = scannerLeft;

                    int digitSum = ((scannerLeft->digit - '0') + carry);
                    int resultDigit = digitSum % 10;
                    
                    resultStr[pos] = resultDigit + '0';
                    pos++;

                    carry = (digitSum / 10 == 0) ? 0 : 1;

                } else { // op2 é maior
                    Node *scannerRight = op2->head;
                    while (scannerRight->next != boundaryRight) {
                        scannerRight = scannerRight->next;
                    }
                    boundaryRight = scannerRight;

                    int digitSum = ((scannerRight->digit - '0') + carry);
                    int resultDigit = digitSum % 10;
                    
                    resultStr[pos] = resultDigit + '0';
                    pos++;

                    carry = (digitSum / 10 == 0) ? 0 : 1;
                }
            }
        }
        
        if (carry > 0) {
            resultStr[pos] = carry + '0';
            pos++;
        }

        // A string foi construída ao contrário (unidades primeiro), precisa inverter
        char tempChar;
        for (int n = 0; n < pos / 2; n++) {
            tempChar = resultStr[n];
            resultStr[n] = resultStr[(pos - 1) - n];
            resultStr[(pos - 1) - n] = tempChar;
        }

        // Cria o BigInt final a partir da string invertida
        BigInt *sumResult = createdBigInt(&resultStr, pos);
        free(ptrToFree);
        
        // O sinal resultante segue o sinal dos operandos originais
        sumResult->sign = (op1->sign == '-') ? '-' : '+';
        return sumResult;

    } else {
        // Se sinais forem opostos, transforma em subtração (Maior - Menor)
        if ((op1->head)->digit >= (op2->head)->digit || op1->size > op2->size) {
            BigInt *subResult = BigInt_minus(op1, op2);
            subResult->sign = op1->sign;
            return subResult;
        } else {
            BigInt *subResult = BigInt_minus(op2, op1);
            subResult->sign = op2->sign;
            return subResult;
        }
    }
}

// Subtrai dois BigInts (Assume op1 >= op2 em módulo)
BigInt *BigInt_minus(BigInt *op1, BigInt *op2) {
    Node *boundaryLeft = NULL;
    Node *boundaryRight = NULL;

    int size_max = op1->size;
    int size_min = op2->size;

    char *resultStr = malloc(sizeof(char) * (size_max + 2));
    char *ptrToFree = resultStr;
    
    int pos = 0;
    int borrow = 0; // "Empresta um"

    for (int i = 0; i < size_max; i++) { 
        int digitLeft = 0;
        int digitRight = 0;
        
        // Encontra o dígito atual do op1 (percorrendo até o limite boundaryLeft)
        Node *scannerLeft = op1->head;
        while (scannerLeft != NULL && scannerLeft->next != boundaryLeft) {
            scannerLeft = scannerLeft->next;
        }
        boundaryLeft = scannerLeft;
        digitLeft = boundaryLeft->digit - '0';

        // Encontra o dígito atual do op2, se houver
        if (i < size_min) {
            Node *scannerRight = op2->head;
            while (scannerRight != NULL && scannerRight->next != boundaryRight) {
                scannerRight = scannerRight->next;
            }
            boundaryRight = scannerRight;
            digitRight = boundaryRight->digit - '0';
        }

        // Aplica o empréstimo anterior
        digitLeft = digitLeft - borrow;

        int value;
        if (digitLeft < digitRight) {
            // Precisa pedir emprestado
            value = (digitLeft + 10) - digitRight;
            borrow = 1; 
        } else {
            value = digitLeft - digitRight;
            borrow = 0; 
        }
        
        resultStr[pos] = value + '0';
        pos++;
    }

    // Inverte a string
    char tempChar;
    for (int n = 0; n < pos / 2; n++) {
        tempChar = resultStr[n];
        resultStr[n] = resultStr[(pos - 1) - n];
        resultStr[(pos - 1) - n] = tempChar;
    }

    // A função createdBigInt cuida de remover zeros à esquerda resultantes da subtração
    BigInt *subResult = createdBigInt(&resultStr, pos);
    free(ptrToFree);
    return subResult;
}

// Compara dois BigInts
// Retorno: 1 se op1 > op2, 2 se op2 > op1, 0 se iguais
int BigInt_compare(BigInt *op1, BigInt *op2) {

    // Comparação baseada no sinal
    if (op1->sign == '-' && op2->sign == '+') {
        return 2; // Negativo < Positivo (Lógica original retornava 2 para r<l? Não, espera. r>l -> 1. O original estava confuso. Mantendo lógica exata do original: 1-> r>l (op2 > op1), 2 -> l>r (op1 > op2))
        // NOTA: O código original diz "//1 -> r>l; 2 -> r<l".
        // Se l é '-' e r é '+', então r é maior. Retorna 1.
        return 1; 

    } else if (op1->sign == '+' && op2->sign == '-') {
        return 2;

    } else if (op1->size > op2->size) {
        if (op1->sign == '-' && op2->sign == '-') {
            return 2; // Se ambos negativos, o de maior tamanho é "menor" (mais negativo). Wait. Se l.size > r.size e ambos negativos, l é "menor" numericamentes (ex -100 vs -10).
            // O código original retorna 1 aqui (r > l). Correto.
            return 1; 
        } else {
            return 2;
        }
    } else if (op1->size < op2->size) {
        if (op1->sign == '-' && op2->sign == '-') {
            return 2; 
        } else {
            return 1;
        }
    } else { 
        // Tamanhos iguais: compara dígito a dígito do início
        Node *scan1 = op1->head;
        Node *scan2 = op2->head;
        
        while (scan1 != NULL || scan2 != NULL) {
           if (scan1->digit > scan2->digit) {
                if (op1->sign == '-' && op2->sign == '-') {
                    return 1; // Ex: -5 vs -4. 5>4, então -5 < -4. r > l.
                } else {
                    return 2;
                }
           } else if (scan1->digit < scan2->digit) {
                if (op1->sign == '-' && op2->sign == '-') {
                    return 2;
                } else {
                    return 1;
                }
           }
            scan1 = scan1->next;
            scan2 = scan2->next;
        }
        return 0; // Iguais
    }
}

void free_BigInt(BigInt **bIntPtr) {
    if (!bIntPtr || !(*bIntPtr)) {
        return;
    }
    
    Node *current = (*bIntPtr)->head;
    while (current != NULL) {
        Node *aux = current;
        current = current->next;
        free(aux);
    }
    
    free(*bIntPtr);
    *bIntPtr = NULL;
}


