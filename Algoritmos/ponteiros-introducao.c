// Bibliotecas
#include <stdio.h> // Entrada e saída padrão

int main()
{
    // Declarações
    int temperatura = 25;

    // Ponteiro para armazenar o endereço de "temperatura"
    int *ptr; // "*" é usado na declaração para indicar que ptr é um ponteiro
    ptr = &temperatura; // "&" é usado para obter o endereço de memória da variável "temperatura"
    // Pode-se também declarar inicializando o ponteiro: int *ptr = &temperatura;

    // Entrada de dados
    printf("\nDigite a temperatura: ");
    
    // scanf coletará um valor inteiro e armazenará no endereço de memória apontado por ptr
    if (scanf("%d", ptr) != 1) {
        printf("Erro na leitura da temperatura!\n");
        return 1; // Retorna um código de erro
    }

    // Condições para verificar a temperatura
    if (*ptr < 0) {
        printf("Temperatura negativa! Que frio!\n");
    }
    else if (*ptr < 20) {
        printf("Temperatura baixa! Vista um casaco!\n");
    }
    else if (*ptr < 30) {
        printf("Temperatura agradavel!\n");
    }
    else if (*ptr >= 30) {
        printf("Temperatura alta! Que calor!\n");
    }

    // Comparação entre o valor armazenado no ponteiro e o endereço de memória da variável
    printf("\n*ptr (temperatura) x ptr (&temperatura): \n");
    printf("*ptr = %d \n", *ptr);   // *ptr desreferencia o ponteiro, mostrando o valor armazenado na variável temperatura
    printf(" ptr = %p \n\n", ptr);  //  ptr mostra o endereço de memória da variável temperatura

    // Fim do programa
    return 0;
}
