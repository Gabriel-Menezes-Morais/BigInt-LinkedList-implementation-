#include <stdio.h>
#include <string.h>
#include "BigInt.h"

int main(){

    //declarando buffers para armazenar os números grandes do fgets e o comando
    char buffer00[1024];
    char buffer01[1024];
    char cmd[50]; 
    scanf("%s", cmd);

    while(cmd[0] != '0'){
        scanf("%s", buffer00);
        int len00 = strlen(buffer00);//armazena o tamanho da string
        char *ptr00 = buffer00;
        BigInt *num00 = createdBigInt(&ptr00, len00);

        scanf("%s", buffer01);
        int len01 = strlen(buffer01);//armazena o tamanho da string
        char *ptr01 = buffer01;
        BigInt *num01 = createdBigInt(&ptr01, len01);

        int clean;
        while((clean = getchar()) != '\n' && clean != EOF);//limpa o buffer, como \n o \0 no final
        //strcmp compara duas strings diferentes e retorna zero no caso de serem iguais
        if(strcmp(cmd, "soma") == 0){ 
            BigInt *sum = BigInt_sum(num00, num01);
            printf("Resultado:: ");
            print(sum);
            printf("\n");
            free_BigInt(&sum);
        }else if(strcmp(cmd, "maior") == 0){
            int sol = BigInt_compare(num00, num01);
            printf("Resultado:: ");
            if(sol == 2){
                printf("True");
            }else{
                printf("False");
            }
            printf("\n");
        }else if(strcmp(cmd, "menor") == 0){
            int sol = BigInt_compare(num00, num01);
            printf("Resultado:: ");
            if(sol == 1){
                printf("True");
            }else{
                printf("False");
            }
            printf("\n");
        }else if(strcmp(cmd, "igual") == 0){
            int sol = BigInt_compare(num00, num01);
            printf("Resultado:: ");
            if(sol == 0){
                printf("True");
            }else{
                printf("False");
            }
            printf("\n");
        }else{
            printf("Invalid Command.\n");
            printf("Repeat correctly.\n");
        }

        free_BigInt(&num00);
        free_BigInt(&num01);
        scanf("%s", cmd);
    }
    return 0;
}