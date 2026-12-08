#include <stdio.h> // Inclusão da biblioteca padrão de entrada e saída

int main() {

    // Variáveis para armazenar as notas
    float nota1, nota2, nota3;

    // Entrada de dados
    printf("\nMedia minima necessaria: 7.0 \nConsidere 10.0 como nota maxima (para cada)\n");

    printf("\nDigite a primeira nota: ");
    scanf("%f", &nota1);

    printf("Digite a segunda nota: ");
    scanf("%f", &nota2);

    printf("Digite a terceira nota: ");
    scanf("%f", &nota3);

    // Cálculo da média
    float media = (nota1 + nota2 + nota3) / 3;
    
    // Saída de dados
    printf("\nA media das notas eh: %.2f\n", media);

    // Verificando a media
    if (media > 10.0) { // Maior que o máximo (10.0) -> ex: ((12+11+10)/3) > 10.0 
        printf("Que nota foi essa? ;-; \nMedia invalida (maior que o maximo!)\n"); 
    }
    else if (media > 7.0) { // Maior que o mínimo
        printf("Parabens! Voce esta aprovado(a).\n"); 
    } 
    else if (media == 7.0) { // Igual ao mínimo (atenção a precisão de float em casos específicos)
        printf("Passou raspando! Ainda assim, voce esta aprovado(a).\n");
    } 
    else { // Menor que o mínimo
        printf("Vish... Voce nao obteve o rendimento necessario para ser aprovado(a).\n");
    }

    // Fim do programa
    printf("\nFim do programa.\n");
    return 0;
}
