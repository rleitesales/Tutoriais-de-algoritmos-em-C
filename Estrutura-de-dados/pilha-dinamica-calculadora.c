// implementar uma estrutura de dados para a pilha, onde os dados devem ser alocados dinamicamente.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

enum OPERACAO {
    EXIBIR = 1, INSERT, DESFAZER, EXIT,
};

struct sCalculo {
    double resultado; // Resultado de uma operação
    char* equacao; // Equacao como string (a + b, a - b, etc.)
};
typedef struct sCalculo Calculo;

struct Node {
    double resultado; // Resultado de uma operação (+,-,*,/,...)
    char* equacao;
    struct Node* next;
};
typedef struct Node node;

// Retorna 1 ou 0 ao verificar se a pilha está vazia
int isVazia(node** topo_ref) {
    return *topo_ref == NULL;
}

// Insere um novo nó no topo da pilha
void push(node** topo_ref, char* equacao, double x) {

    node* novo = (node*)malloc(sizeof(node));

    if (novo == NULL) {
        return; // Sai da função se não conseguir alocar memória
    }

    // Escreve no nó
    novo->resultado = x;
    novo->equacao = strdup(equacao); 
    novo->next = *topo_ref; // O próximo nó do novo nó será o nó atual da pilha (topo)

    // Atualiza o topo da pilha para apontar para o novo nó
    *topo_ref = novo;
}

// Retorna o resultado e remove o nó da pilha
double pop(node** topo_ref) {
    if (isVazia(topo_ref)) {
        return 0;
    }
    // Ponteiro para o nó a ser removido
    node* remover = *topo_ref;
    *topo_ref = (*topo_ref)->next; // Atualiza o topo para o próximo nó

    // Armazena o resultado do nó removido antes de liberar a memória
    double resRemovido = remover->resultado;

    // Libera a memória alocada para o nó removido
    free(remover->equacao);
    free(remover);
    return resRemovido;
}

// Função para exibir os elementos da pilha
void printStack(node* topo) {
    if (isVazia(&topo)) { // node* topo_ref => &topo
        printf("Pilha vazia!\n");
        return;
    }
    printf("\nElementos da pilha:\n");
    node* atual = topo;
    while (atual != NULL) {
        printf("Equacao: %s | Resultado: %.2lf\n", 
            atual->equacao, atual->resultado);
        atual = atual->next;
    }
}

// Função para ler um número (double) de forma segura
double inputN(const char *mensagem) {
    int ch;
    double valor;
    while (1) {
        printf("%s", mensagem);
        if (scanf("%lf", &valor) == 1) {
            while ((ch = getchar()) != '\n' && ch != EOF);
            return valor;
        }
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Entrada invalida! Tente novamente. ");
    }
}

// Função para calcular uma operação matemática - Retorna uma struct Calculo com a equação e o resultado
Calculo calcular() {
    double a, b;
    char operador;
    char buffer[100]; // Buffer para ler a equacao como string - snprintf

    a = inputN("\n[Nova equacao]\nDigite um numero: ");
    b = inputN("Digite outro numero: ");

    while (1) {
        /* Retorna um operador valido */ 
        printf("Digite o operador (+, -, *, /, 'p' (potencia), 'r' (raiz): ");
        scanf(" %c", &operador);

        // Valida a entradas
        if (operador == '/' && b == 0) {
            printf("Erro: Divisao por zero nao e permitida.\n");
            return calcular(); // Chama a função novamente para reiniciar o processo
        }
        else if (operador == 'r' && (a < 0 || b == 0)) {
            printf("Erro: O radicando não pode ser negativo e o índice não pode ser zero.\n");
            return calcular(); // Chama a função novamente para reiniciar o processo
        }

        if (operador == '+') {
            Calculo newCalc;
            newCalc.resultado = a+b;
            snprintf(buffer, sizeof(buffer), "%.2lf + %.2lf = %.2lf", a, b, newCalc.resultado);
            newCalc.equacao = strdup(buffer);
            return newCalc;
        }
        else if (operador == '-') {
            Calculo newCalc;
            newCalc.resultado = a-b;
            snprintf(buffer, sizeof(buffer), "%.2lf - %.2lf = %.2lf", a, b, newCalc.resultado);
            newCalc.equacao = strdup(buffer);
            return newCalc;
        }
        else if (operador == '*') {
            Calculo newCalc;
            newCalc.resultado = a*b;
            snprintf(buffer, sizeof(buffer), "%.2lf * %.2lf = %.2lf", a, b, newCalc.resultado);
            newCalc.equacao = strdup(buffer);
            return newCalc;
        }
        else if (operador == '/') {
            Calculo newCalc;
            newCalc.resultado = a/b;
            snprintf(buffer, sizeof(buffer), "%.2lf / %.2lf = %.2lf", a, b, newCalc.resultado);
            newCalc.equacao = strdup(buffer);
            return newCalc;
        }
        else if (operador == 'p' || operador == 'P' || operador == '^') {
            Calculo newCalc;
            newCalc.resultado = pow(a, b);
            snprintf(buffer, sizeof(buffer), "%.2lf ^ %.2lf = %.2lf", a, b, newCalc.resultado);
            newCalc.equacao = strdup(buffer);
            return newCalc;
        }
        else if (operador == 'r' || operador == 'R') {
            Calculo newCalc;
            newCalc.resultado = pow(a, 1.0/b); // Raiz: a^(1/b)
            snprintf(buffer, sizeof(buffer), "%.2lf ^(1/%.2lf) = %.2lf", a, b, newCalc.resultado);
            newCalc.equacao = strdup(buffer);
            return newCalc;
        }
        else {
            printf("Operador invalido! Tente novamente.\n");
        }
    }
}

int main() {

    // Variáveis para armazenar o cálculo e o resultado removido
    Calculo newCalc;
    double resultadoRemovido;
    
    // Inicia a pilha
    node* topo = NULL;

    // Loop principal do programa
    while (1) {
        printf("\nQual operacao deseja realizar? \n%d.Exibir lista \n%d.Inserir \n%d.Remover \n%d.Encerrar",
            EXIBIR, INSERT, DESFAZER, EXIT);
        int escFunc = inputN("\n> ");

        // Switch para tratar a escolha do usuário
        switch (escFunc) {
        case EXIBIR:
            // Exibe os elementos da pilha
            printStack(topo);
            break;

        case INSERT:
            // Calcula a equação e insere na pilha
            newCalc = calcular();
            push(&topo, newCalc.equacao, newCalc.resultado);
            break;

        case DESFAZER:
            // Remove o último elemento da pilha
            if (!isVazia(&topo)) {
                resultadoRemovido = pop(&topo);
                printf("Resultado removido: %.2lf\n", resultadoRemovido);
            }
            else {
                printf("Sem elementos para remover!\n");
            }
            break;

        case EXIT:
            // Libera a memória da pilha antes de encerrar o programa
            printf("\nRemovendo todos os elementos da pilha antes de encerrar...\n");
            while (!isVazia(&topo)) {
                resultadoRemovido = pop(&topo);
                printf("Resultado removido: %.2lf\n", resultadoRemovido);
            }
            // Fim do programa
            printf("\nPrograma encerrado.\n");
            return 0;
        
        default:
            break;
        }
    }
}
