#include <stdio.h> // Biblioteca para Entrada e Saída de informações (printf, scanf...)
#include <string.h> // Biblioteca para manipulação de strings

int main() {
    // =========================================================================
    // 1. EXECUÇÃO SEGURA: usando strncpy() e garantindo o terminador nulo '\0'
    // =========================================================================
    // char nome[11] tem capacidade para 10 caracteres úteis + '\0' (11 bytes no total).
    // A string inicial "amigo" ocupa apenas 5 caracteres + '\0'.
    char nome[11] = "amigo";
    int senha = 12345678;

    // Buffer temporário com o mesmo tamanho de 'nome' (10 caracteres + '\0').
    char nomeTmp[11];

    // Em C não se atribui strings com '='; usa-se strcpy() / strncpy() para copiar conteúdo.
    strcpy(nomeTmp, "...");

    printf("=== PARTE 1: EXECUCAO SEGURA ===\n");
    printf("Estado inicial -> Ola %s | Senha: %d\n", nome, senha);

    // %10s limita a leitura a no máximo 10 caracteres para não estourar 'nomeTmp[11]'.
    printf("Digite um novo nome (ate 10 caracteres): ");
    if (scanf("%10s", nomeTmp) == 1) {
        // strncpy() limita a cópia ao tamanho disponível no destino para evitar estouro de buffer.
        strncpy(nome, nomeTmp, sizeof(nome) - 1);

        // Garante explicitamente o encerramento da string com '\0', caso 'nomeTmp' tenha 10+ chars.
        nome[sizeof(nome) - 1] = '\0';
    }

    printf("Apos copia segura -> Ola %s | Senha: %d\n\n", nome, senha);

    // =========================================================================
    // 2. EXECUÇÃO VULNERÁVEL: usando strcpy() sem limite de tamanho
    // =========================================================================
    // Reinicializa 'nome' e 'senha' para comparar o comportamento inseguro.
    strcpy(nome, "amigo");
    senha = 12345678;

    // Estrutura usada apenas para demonstrar de forma controlada e didática um
    // estouro de buffer (buffer overflow) de 'bufferVulneravel' sobre 'senhaAdjacente'.
    // Nota: em memória, a ordem real de variáveis locais na pilha depende do compilador
    // e da arquitetura, então agrupar em struct torna o efeito didático mais previsível.
    struct {
        char bufferVulneravel[11]; // Capacidade: 10 caracteres + '\0'
        int senhaAdjacente;        // Campo logo após o buffer na struct
    } contexto = { "amigo", 12345678 };

    // Entrada propositalmente maior que 10 caracteres para simular um input excessivo
    // sem depender de comportamento indefinido solto na pilha.
    const char *entradaLonga = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    printf("=== PARTE 2: EXECUCAO VULNERAVEL (DEMONSTRACAO) ===\n");
    printf("Antes do strcpy inseguro -> Nome: %s | Senha: %d\n", contexto.bufferVulneravel, contexto.senhaAdjacente);
    printf("Tentando copiar string de %zu caracteres para um buffer de %zu bytes...\n",
           strlen(entradaLonga), sizeof(contexto.bufferVulneravel));

    // VULNERABILIDADE: strcpy() copia toda a string de origem até encontrar '\0',
    // sem verificar o tamanho de 'contexto.bufferVulneravel'. Isso sobrescreve bytes
    // além do limite do array (buffer overflow), podendo alterar dados vizinhos.
    strcpy(contexto.bufferVulneravel, entradaLonga);

    printf("Apos strcpy inseguro -> Nome: %s | Senha: %d\n", contexto.bufferVulneravel, contexto.senhaAdjacente);

    // Observação didática: o código abaixo ilustra que, em variáveis locais separadas
    // na pilha (como 'nome' e 'senha' acima), o compilador pode organizar endereços
    // em ordem diferente da declaração e aplicar proteções de stack/alinhamento.
    printf("(Nota: variaveis locais separadas na pilha podem nao se comportar igual a campos contiguos.)\n");

    // Fim do programa
    return 0;
}
