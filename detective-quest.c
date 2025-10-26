
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct para representar um cômodo da mansão
typedef struct Sala {
    char nome[50];
    char pista[100]; // String opcional para a pista (vazia se não houver)
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// Struct para representar um nó da árvore BST de pistas
typedef struct PistaNode {
    char pista[100];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

// Função para criar dinamicamente um cômodo com ou sem pista
Sala* criarSala(char* nome, char* pista) {
    Sala* nova = (Sala*)malloc(sizeof(Sala));
    if (nova == NULL) {
        printf("Erro de alocação de memória.\n");
        exit(1);
    }
    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);
    nova->esquerda = NULL;
    nova->direita = NULL;
    return nova;
}

// Função para inserir uma nova pista na árvore BST de pistas
PistaNode* inserirPista(PistaNode* raiz, char* pista) {
    if (raiz == NULL) {
        PistaNode* nova = (PistaNode*)malloc(sizeof(PistaNode));
        if (nova == NULL) {
            printf("Erro de alocação de memória.\n");
            exit(1);
        }
        strcpy(nova->pista, pista);
        nova->esquerda = NULL;
        nova->direita = NULL;
        return nova;
    }
    if (strcmp(pista, raiz->pista) < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else {
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    return raiz;
}

// Função para imprimir a árvore de pistas em ordem alfabética (inorder traversal)
void exibirPistas(PistaNode* raiz) {
    if (raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf("%s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}

// Função para controlar a navegação entre salas e coleta de pistas
void explorarSalasComPistas(Sala* raiz, PistaNode** pistas) {
    Sala* atual = raiz;
    while (1) {
        printf("Você está em: %s\n", atual->nome);
        if (strlen(atual->pista) > 0) {
            printf("Pista encontrada: %s\n", atual->pista);
            *pistas = inserirPista(*pistas, atual->pista);
        }
        if (atual->esquerda == NULL && atual->direita == NULL) {
            printf("Esta sala não tem caminhos disponíveis. Fim da exploração.\n");
            break;
        }
        char opcao;
        printf("Escolha: esquerda (e), direita (d) ou sair (s): ");
        scanf(" %c", &opcao);
        if (opcao == 'e' && atual->esquerda != NULL) {
            atual = atual->esquerda;
        } else if (opcao == 'd' && atual->direita != NULL) {
            atual = atual->direita;
        } else if (opcao == 's') {
            break;
        } else {
            printf("Opção inválida ou caminho indisponível. Tente novamente.\n");
        }
    }
}

int main() {
    // Criação do mapa fixo da mansão (árvore binária)
    Sala* hall = criarSala("Hall de Entrada", "");
    Sala* salaEstar = criarSala("Sala de Estar", "Chave encontrada");
    Sala* cozinha = criarSala("Cozinha", "Bilhete suspeito");
    Sala* biblioteca = criarSala("Biblioteca", "Livro antigo");
    Sala* quarto = criarSala("Quarto", "Diário secreto");

    // Conectando as salas (estrutura da árvore)
    hall->esquerda = salaEstar;
    hall->direita = cozinha;
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = quarto;
    // Cozinha não tem filhos para este exemplo

    // Inicializando a árvore BST de pistas
    PistaNode* pistas = NULL;

    // Iniciando a exploração a partir do Hall de Entrada
    explorarSalasComPistas(hall, &pistas);

    // Exibindo todas as pistas coletadas em ordem alfabética
    printf("\nPistas coletadas em ordem alfabética:\n");
    exibirPistas(pistas);

    // Liberação de memória (simplificada, apenas para as pistas neste exemplo)
    // Em um programa completo, seria necessário liberar toda a árvore de salas e pistas recursivamente.
    // Omitido aqui para brevidade, mas em produção, implemente funções de liberação.

    return 0;
}
