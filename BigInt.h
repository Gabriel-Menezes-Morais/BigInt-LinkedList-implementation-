#include <stdio.h>
#ifndef BIGINT_H
#define BIGINT_H

typedef struct bigint BigInt;

    BigInt *createdBigInt(char **num, int len);
    int insert_node(BigInt *l, int pos, char value, int *flag);
    void print(BigInt *l);
    int BigInt_compare(BigInt *l, BigInt *r);
    BigInt *BigInt_sum(BigInt *l, BigInt *r);
    BigInt *BigInt_minus(BigInt *l, BigInt *r);
    void free_BigInt(BigInt **l); 
    
#endif