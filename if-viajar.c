#include <stdio.h> // Biblioteca padrão de entrada e saída

int main() {
    // Variáveis para armazenar informações do viajante
    char nome[50];
    int idade;
    int isAccompanied; // '0' para falso e '1' para verdadeiro, pois em C não existe tipo booleano nativo.

    // Solicitando dados do viajante
    printf("\nDigite seu nome: \n> ");
    scanf("%49s", nome); // Limita a entrada a 49 caracteres para evitar estouro de buffer
    printf("Digite sua idade: \n> ");
    scanf("%d", &idade);
    printf("Voce esta acompanhado? \n0.Nao | 1.Sim: \n> ");
    scanf("%d", &isAccompanied);

    // Verificar elegibilidade do viajante
    // '&&' é o operador lógico "E" em C, que retorna verdadeiro se ambos os lados forem verdadeiros
    // '||' é o operador lógico "OU" em C, que retorna verdadeiro se pelo menos um dos lados for verdadeiro
    
    // Caso de idade inválida
    if (idade < 0 || idade > 120) { // Caso de "menor que o mínimo ou maior que o máximo"
        printf("\nNao podemos aceitar passageiros com essa idade. Lamentamos.\n");
    }
    else if (isAccompanied != 0 && isAccompanied != 1) {
        printf("\nEntrada invalida para acompanhamento. Use 0 para nao e 1 para sim.\n");
    }
    // Caso de menor de idade sem acompanhante
    else if (idade < 18 && !isAccompanied) { 
        printf("\nVoce nao pode viajar sozinho(a) sem acompanhamento de responsavel.\n");
    } 
    // Caso de menor de idade com acompanhante
    else if (idade < 18 && isAccompanied == 1) { 
        printf("\nVoce eh menor de idade, mas esta acompanhado(a). \nPode viajar.\n");
    } 
    // Caso de maior de idade sem acompanhante
    else if (idade >= 18 && !isAccompanied) {
        printf("\nAproveite a viagem.\n");
    }
    // Caso de maior de idade com acompanhante
    else if (idade >= 18 && isAccompanied == 1) { 
        printf("\nAproveite a viagem com sua companhia.\n");
    }

    // Fim do programa
    printf("\nFim do programa.\n");
    return 0;
}
