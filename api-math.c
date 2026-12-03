#include <stdio.h> // Entrada e saída
#include <math.h> // Funções matemáticas

int main() {

    // Declaração de variáveis
    double num;

    // Atribuindo o endereço de num ao ponteiro ptrNum
    double *ptrNum = &num; 

    // Entrada de dados
    printf("\nDigite um numero: ");
    // Vai no endereço de memória de num e armazena o valor digitado
    scanf("%lf", ptrNum); // 'lf' lê 'long float' (double)

    // Raiz quadrada
    double raiz = sqrt(*ptrNum);
    printf("Raiz quadrada: %.2f\n", raiz);

    // Potência
    double potencia = pow(*ptrNum, 2);
    printf("%.2f ao quadrado: %.2f\n", *ptrNum, potencia);

    // Fim do programa
    return 0;
}
