#include <stdio.h>

int main() {
    // Variáveis
    int n1, n2, n3;
    int soma, subtr, mult;
    double divis;
    
    // Entrada de dados
    printf("Digite 3 numeros inteiros (termos 'A', 'B' e 'C'):\n> ");   
    scanf("%d", &n1); // 'scanf' vai pegar o primeiro número inteiro (%d) que encontrar e guardar no endereço de memória (&) de n1.
    scanf("%d", &n2);
    scanf("%d", &n3);
    
    // 1. Operadores Aritméticos
    soma = n1 + n2 + n3;
    subtr = n1 - n2 - n3;
    mult = n1 * n2 * n3;
    
    printf("\nSoma: %d \n", soma);
    printf("Subtracao: %d \n", subtr);
    printf("Multiplicacao: %d \n", mult);
    
    // Evitar divisão por 0
    if (n2 != 0 && n3 != 0) {
        divis = (double)n1 / (double)n2 / (double)n3; // Convertendo inteiros para double na divisão
        printf("Divisao: %.2lf \n\n", divis); // %.2lf mostrará apenas 2 dígitos decimais ('long float' para 'double').
    }
    else {
        printf("Nao foi possivel calcular: Houve divisao por 0.\n\n");
    }
    
    // 2. Operadores Relacionais
    
    // A > B ?
    if (n1 > n2) {
        printf("'A' eh maior que 'B'.\n [%d > %d]\n\n", n1, n2);
    } 
    else {
        printf("'A' nao eh maior que 'B'.\n [%d <= %d]\n\n", n1, n2);
    }
    
    // B < C ?
    if (n2 < n3) {
        printf("'B' eh menor que 'C'.\n [%d < %d]\n\n", n2, n3);
    }
    else {
        printf("'B' nao eh menor que 'C'.\n [%d >= %d]\n\n", n2, n3);
    }
    
    // (A > 0) && (B % 2 == 0) --> A é positivo e B é Par? Ambas devem ser verdadeiras
    if ( (n1 > 0) && (n2 % 2 == 0) ) {
        printf("'A' eh POSITIVO e 'B' eh PAR.\n [%d > 0 && %d %% 2 == 0]\n", 
            n1, 
            n2
        );
    }
    else {
        printf("Para atender as condicoes especiais, os termos A e B devem, respectivamente, ser POSITIVO e PAR.\n");
    }
    
    // Fim do programa.
    printf("\nFim do programa.\n");
    return 0;
}
