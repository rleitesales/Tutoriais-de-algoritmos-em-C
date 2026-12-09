#include <stdio.h> // Entrada e Saída
#include <string.h> // Manipulação de strings

// Estrutura: Pode possuir vários tipos de dados diferentes, iclusive outras structs
struct Aluno {
    char nome[100]; // Tamanho predefinido de caracteres: 99 úteis + 1 terminador nulo (\0) = 100.
    int idade;
    float nota1, nota2, media;
};

int main() {
    // Criando uma variável ("instância") do tipo struct Aluno
    struct Aluno aluno1;
    
    // Preenchendo os atributos
    aluno1.idade = 19;
    aluno1.nota1 = 8.5;
    aluno1.nota2 = 7.0;
    aluno1.media = (aluno1.nota1 + aluno1.nota2) / 2.0;

    // Em C, não é possível fazer aluno1.nome = "William Smite" diretamente em um array;
    // Usamos strcpy para copiar o texto para dentro do array nome[100].
    strcpy(aluno1.nome, "William Smite"); 

    // Saída de dados
    printf("Nome..: %s\n", aluno1.nome);
    printf("Idade.: %d\n", aluno1.idade);
    printf("Nota1.: %.1f\n", aluno1.nota1);
    printf("Nota2.: %.1f\n", aluno1.nota2);
    printf("Media.: %.1f\n", aluno1.media);
    
    // Fim do programa
    return 0; 
}
