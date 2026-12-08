#include <stdio.h> // Entrada e Saída de dados (scanf, printf, getchar...)

int main() {
    // Variáveis
    int n;  // Número atual
    int rSoma = 0; // Resultado acumulado da soma

    // Loop infinito
    while (1) {

        // Entrada de dados
        printf("Digite um numero inteiro para somar (0.Sair): ");

        // Validação do tipo (int)
        if ( scanf("%d", &n) != 1) { // Se não retornar sucesso na leitura...
            printf("Erro na entrada de dados.\n"); // Mensagem de erro

            // Limpa todo o buffer do teclado até encontrar o 'Enter' ('\n')
            int chr;
            while ( (chr = getchar()) != '\n' && chr != EOF );            
            // scanf("%*c"); Seria uma alternativa mais simples, porém, descarta apenas um caractere por vez, gerando erros repetidos se digitar uma palavra, por exemplo.

            // Pula a soma e pede um número novamente (vai para a próxima iteração do loop)
            continue; 
        }

        // Condição de parada
        if (n == 0) {
            break; // Sai do loop.
        }
        
        // Calcula a soma
        rSoma += n;
    }
    
    // Mostra resultado final e encerra.
    printf("\nResultado final: '%d'\n", rSoma);
    printf("\nPrograma encerrado.\n");
    return 0;
}
