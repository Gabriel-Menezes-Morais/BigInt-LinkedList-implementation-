# BigInt (Linked List Implementation)

Este projeto consiste em uma biblioteca em **C** para manipulação de números inteiros de precisão arbitrária (**BigInt**), utilizando **Listas Simplesmente Encadeadas** para armazenar os dígitos.

O objetivo principal é lidar com operações matemáticas em números que excedem os limites dos tipos primitivos padrão da linguagem C (como `long long int`), permitindo cálculos com números de tamanho virtualmente infinito (limitado apenas pela memória do sistema).

## 📋 Funcionalidades

* **Precisão Arbitrária:** Suporte a números com qualquer quantidade de dígitos.
* **Suporte a Sinais:** Manipulação correta de números positivos (`+`) e negativos (`-`).
* **Operações Aritméticas:**
    * Soma (considerando regras de sinais).
    * Subtração (implícita na lógica da soma com sinais opostos).
* **Operações de Comparação:**
    * Maior que (`>`)
    * Menor que (`<`)
    * Igual a (`==`)
* **Gerenciamento de Memória:** Funções dedicadas para alocação e liberação correta dos nós da lista.

## 🛠️ Implementação Técnica

Diferente de implementações baseadas em vetores (arrays), este projeto utiliza uma estrutura de dados dinâmica:

* **Estrutura do Nó:** Cada dígito do número é armazenado em um nó de uma lista encadeada.
* **Algoritmo de Operação:** As operações aritméticas simulam o cálculo manual (da direita para a esquerda).
    * *Nota:* Como a lista é simplesmente encadeada, o algoritmo percorre a lista repetidamente para encontrar o "último dígito não processado" a cada passo da soma/subtração.
* **Tratamento de Zeros:** O sistema possui lógica para ignorar zeros à esquerda durante a criação do BigInt.

### Estruturas de Dados (`BigInt.h`)

```c
typedef struct node {
    char digit;       // Armazena o dígito ('0'-'9')
    struct node *next;
} Node;

struct bigint {
    Node *head;       // Ponteiro para o início do número (dígito mais significativo)
    int size;         // Quantidade de dígitos
    char sign;        // Sinal do número ('+' ou '-')
};
```

## 🚀 Como Compilar e Executar

Este projeto inclui um `Makefile` para facilitar a compilação. Certifique-se de ter o `gcc` e o `make` instalados.

### 1. Compilar o projeto
No terminal, execute:
```bash
make
```
Isso gerará o executável `main`.

### 2. Executar
```bash
make run
# ou
./main
```

### 3. Limpar arquivos objetos
Para remover os arquivos compilados (`.o` e o executável):
```bash
make clean
```

## 📖 Como Usar (Interface CLI)

O arquivo `main.c` implementa uma interface de linha de comando simples para testar a biblioteca. O programa espera um comando seguido de dois números grandes.

### Formato de Entrada
```text
[comando] [numero1] [numero2]
```

### Comandos Disponíveis
* `soma`: Realiza a soma de num1 e num2.
* `maior`: Verifica se num1 > num2 (Retorna True/False).
* `menor`: Verifica se num1 < num2 (Retorna True/False).
* `igual`: Verifica se num1 == num2 (Retorna True/False).
* `0`: Encerra o programa.

### Exemplos de Execução

**Soma de dois números positivos:**
```bash
soma 1000000000000000000 5
# Saída esperada: Resultado:: +1000000000000000005
```

**Soma com números negativos:**
```bash
soma -50 20
# Saída esperada: Resultado:: -30
```

**Comparação:**
```bash
maior 9999999999 1111111111
# Saída esperada: Resultado:: True
```

**Sair do programa:**
Digitar `0` no início da linha encerra a execução.

## 📂 Estrutura de Arquivos

* `BigInt.c`: Implementação das funções lógicas (criação, inserção, soma, comparação).
* `BigInt.h`: Arquivo de cabeçalho com as definições das estruturas e protótipos.
* `main.c`: Programa principal (driver code) para testes via terminal.
* `Makefile`: Script de automação de compilação.

## ⚠️ Limitações Conhecidas

* **Complexidade de Tempo:** Devido ao uso de lista simplesmente encadeada e a necessidade de acessar os dígitos do menos significativo para o mais significativo durante a soma, o algoritmo realiza travessias repetidas na lista, resultando em complexidade quadrática O(N^2) para operações aritméticas.
* **Multiplicação e Divisão:** Ainda não implementadas nesta versão.

---
*Desenvolvido para fins educacionais sobre Estruturas de Dados e Algoritmos em C.*