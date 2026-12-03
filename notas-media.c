// Inclusão da biblioteca padrão de entrada e saída
#include <stdio.h> 

int main() {

    // Variáveis para armazenar as notas
    float nota1, nota2, nota3;

    // Entrada de dados
    printf("\nDigite a primeira nota: ");
    scanf("%f", &nota1);

    printf("Digite a segunda nota: ");
    scanf("%f", &nota2);

    printf("Digite a terceira nota: ");
    scanf("%f", &nota3);

    // Cálculo da média
    float media = (nota1 + nota2 + nota3) / 3;

    // Saída de dados
    printf("A media das notas eh: %.2f\n", media);

    // Fim do programa
    printf("\nFim do programa.\n");
    return 0;
}
