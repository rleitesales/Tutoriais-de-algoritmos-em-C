#include <stdio.h> // Input/Output de dados
#include <stdlib.h> // Memória e etc
#include <string.h> // Manipulação de strings

// enum para operações da lista
enum OPERACOES {
    EXIBIR = 1,
    INSERIR,
    REMOVER,
    ENCERRAR
};

// Definição da estrutura do nó da Lista (struct Node)
struct Node {
    int id; // identificador do nó
    char* tarefa; // ponteiro que aponta para o primeiro caractere da string
    struct Node* next; // ponteiro para o próximo nó da lista
};

// Apelido para 'struct Node', permitindo usar apenas 'Node' nas chamadas
typedef struct Node Node; 

// Função para criar um novo nó com uma string (retorna o endereço do nó criado, tipo 'Node*', ou seja, 'struct Node*')
Node* criarTarefa(Node* head, int newId, char* newTarefa) {

    // Reserva memória do tamanho da struct Node e retorna o endereço do bloco de memória alocado
    Node* atualNode = (Node*)malloc(sizeof(Node)); 

    if (atualNode == NULL) {
        printf("\n[Falha ao alocar memoria]\n");
        return head;
    }

    // Atributos da struct (a "entidade") preenchidos, agora tem que ver onde colocar na lista.
    atualNode->id = newId;
    atualNode->tarefa = strdup(newTarefa); // strdup aloca memória e copia a string para lá
    atualNode->next = NULL;
    
    // Se é o primeiro item, retorna.
    if (head == NULL) {     
        printf("\nTarefa adicionada! (head) -> ID: %d | Tarefa: '%s'\n", 
            atualNode->id, atualNode->tarefa);
        return atualNode;
    }
    // Ou percorre a lista e insere no fim.
    else { 
        Node* atual = head; // Ponteiro auxiliar

        // Avança até chegar no final da lista (onde o próximo nó é NULL)
        while (atual->next != NULL) {
            atual = atual->next; 
        }

        // Chegou. Encaixando novo nó no fim
        atual->next = atualNode; 

        printf("\nTarefa adicionada! ID: %d | Tarefa: '%s'\n", 
            atualNode->id, atualNode->tarefa);
        
        // Retornando a lista completa
        return head; 
    }
}

// Procura o ID inserido no head fornecido e remove a tarefa correspondente, se houver.
Node* removerTarefa(Node* head, int idTaskToRemove) {

    // Quando começar vazia
    if (head == NULL) {
        printf("\n[Nenhuma tarefa registrada]\n");
        return head;
    }
    
    // Se o nó atual for o alvo da remoção:
    if (head->id == idTaskToRemove) {

            printf("\n[Removendo Tarefa no inicio] -> ID: %d | Tarefa: '%s'\n", 
                idTaskToRemove, head->tarefa);

            // Ponteiro para o nó a ser removido
            Node* noParaRemover = head;
            
            // O próximo nó torna-se o primeiro.
            head = head->next;
            
            // Remover nós
            free(noParaRemover->tarefa);
            free(noParaRemover);
            
            // head não tem nó anterior, assim, apenas atualiza head.
            printf("[Tarefa removida!]\n");
            return head;
    }
    
    // Quando for outro nó:
    Node* nodePrev = head; // ptr para atualizar o next do anterior do noParaRemover
    Node* nodeCurrent = nodePrev->next; // ptr do nó atual

    // Percorre a lista até encontrar o nó com o ID correspondente ou chegar ao final da lista
    while (nodeCurrent != NULL) {

        // Se o próximo nó for o alvo da remoção
        if (nodeCurrent->id == idTaskToRemove) {
            
            printf("\n[Removendo Tarefa] -> ID: %d | Tarefa: '%s'\n", 
                idTaskToRemove, nodeCurrent->tarefa);

            // Primeiro, guarda a ref. do nó a ser removido
            Node* noParaRemover = nodeCurrent;

            // Depois, avança o Atual
            nodeCurrent = nodeCurrent->next;
            
            // Em seguida, atualiza o anterior para apontar ao novo Atual
            nodePrev->next = nodeCurrent;

            // Enfim, remove o nó (filho 'char* Node' e depois o pai 'Node')
            free(noParaRemover->tarefa);
            free(noParaRemover);

            printf("[Tarefa removida!]\n");
            return head;
        }
        
        // Avança para o próximo nó
        nodePrev = nodeCurrent;
        nodeCurrent = nodeCurrent->next;
    }

    // Não achou nada? Então:
    printf("\n[A tarefa solicitada para remocao nao pode ser encontrada]\n");
    return head;
}

// Função para imprimir a lista ligada
void exibirTarefas(Node* head) {

    // Quando começar vazia
    if (head == NULL) {
        printf("\n[Nenhuma tarefa registrada]\n");
        return;
    }

    // Msg - Cabeçalho
    printf("\n[Lista ligada]\n");

    // Enquanto for um nó não NULL
    while (head != NULL) {
        // Mostra os dados do nó atual
        printf("ID: %d | Tarefa: '%s' \n", head->id, head->tarefa);
        // Avança para o próximo nó
        head = head->next;
    }
    // Acabou. Chegou no último nó
    // Msg - Rodapé
    printf("[Fim da lista]\n");
}

// Limpa a lista (usar quando encerrar o programa, por exemplo)
Node* limparLista(Node* head) {
    printf("\n[Limpando a lista...]\n");
    while (head != NULL) {
        // Ponteiro para o nó a ser removido
        Node* noParaRemover = head;
        
        // O próximo nó torna-se o primeiro.
        head = head->next;
        
        // Remover nós
        free(noParaRemover->tarefa);
        free(noParaRemover);
    }
    printf("[Limpeza concluida!]\n");
    return NULL;
}

int main() {
    
    // Iniciando a lista ligada vazia
    struct Node* head = NULL; // head é o ponteiro para o primeiro item da lista.

    // Controle de loop
    int encerrar = 0; // Aqui eu escolhi usar os números mesmo ao invés da biblioteca com 'true' e 'false'
    int escFunc;
    char newTask[101];
    int idTarget;

    while (!encerrar) {
        printf("\nQual operacao deseja realizar? \n%d.Exibir lista \n%d.Inserir \n%d.Remover \n%d.Encerrar \n> ",
            EXIBIR, INSERIR, REMOVER, ENCERRAR);
        scanf("%d", &escFunc);
        scanf("%*c"); // limpa buffer

        switch (escFunc) {
        case EXIBIR:
            exibirTarefas(head);
            break;

        case INSERIR:
            // Entrada de dados
            printf("\nQual a nova tarefa? (ate 100 caracteres) \n> ");
            fgets(newTask, sizeof(newTask), stdin); // Usando fgets, podemos coletar todos os caracteres, incluindo espaços
            newTask[strcspn(newTask, "\n<")] = '\0'; // Cortamos a string aqui, quando houver um '\n' (adicionei '<' pois estava invadindo o fgets)

            printf("Digite um ID para essa tarefa:\n> "); // Como não tratamos duplicações de IDs, é possível cadastrar vários itens com o mesmo ID.
            scanf("%d", &idTarget);
            scanf("%*c"); // limpa buffer

            // Alocando nós na memória
            head = criarTarefa(head, idTarget, newTask);

            // Mostra o resultado
            exibirTarefas(head);
            break;
        
        case REMOVER:
            // Valida
            if (head == NULL) {
                exibirTarefas(head);
                break;
            }
            
            // Entrada de dados
            printf("\nDigite o Id da tarefa a ser excluida:\n> "); // Quando houver diversos produtos com o mesmo ID, apenas a primeira correspondência será removida.
            scanf("%d", &idTarget);
            scanf("%*c"); // limpa buffer

            // Executa a função
            head = removerTarefa(head, idTarget);

            // Mostra o resultado
            exibirTarefas(head);
            break;

        case ENCERRAR:
            // head deve ser 'atualizado' em todas as inserções e remoções
            head = limparLista(head);
            exibirTarefas(head);
            encerrar = 1;
            break;
            
        default:
            printf("\nOperacao invalida.\n");
            break;
        }
    }
    // Fim.
    printf("\nPrograma encerrado.\n");
	return 0;
}
