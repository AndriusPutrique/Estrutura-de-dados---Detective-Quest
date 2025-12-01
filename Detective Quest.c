#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 10

// -------------------------
// STRUCT DA ÁRVORE DA MANSÃO
// -------------------------
typedef struct Sala {
    char nome[40];
    char pista[80];        // Pista existente na sala
    struct Sala *esq;
    struct Sala *dir;
} Sala;

// -------------------------
// STRUCT DA BST DAS PISTAS
// -------------------------
typedef struct PistaNode {
    char pista[80];
    struct PistaNode *esq;
    struct PistaNode *dir;
} PistaNode;

// -------------------------
// TABELA HASH DE PISTAS → SUSPEITOS
// -------------------------
typedef struct HashItem {
    char pista[80];
    char suspeito[40];
} HashItem;

HashItem tabela[TAM_HASH];

// -------------------------
// FUNÇÃO HASH
// -------------------------
int hash(char *str) {
    int soma = 0;
    for (int i = 0; str[i] != '\0'; i++)
        soma += str[i];
    return soma % TAM_HASH;
}

// -------------------------
// CRIAR SALA (NÓ DA ÁRVORE)
// -------------------------
Sala* criarSala(char *nome, char *pista) {
    Sala *s = (Sala*) malloc(sizeof(Sala));
    strcpy(s->nome, nome);
    strcpy(s->pista, pista);
    s->esq = NULL;
    s->dir = NULL;
    return s;
}

// -------------------------
// INSERIR PISTA NA BST
// -------------------------
PistaNode* inserirPista(PistaNode *raiz, char *pista) {
    if (raiz == NULL) {
        PistaNode *novo = (PistaNode*) malloc(sizeof(PistaNode));
        strcpy(novo->pista, pista);
        novo->esq = novo->dir = NULL;
        return novo;
    }
    if (strcmp(pista, raiz->pista) < 0)
        raiz->esq = inserirPista(raiz->esq, pista);
    else if (strcmp(pista, raiz->pista) > 0)
        raiz->dir = inserirPista(raiz->dir, pista);
    return raiz;
}

// -------------------------
// EXIBIR PISTAS (EM ORDEM)
// -------------------------
void mostrarPistas(PistaNode *raiz) {
    if (raiz == NULL) return;
    mostrarPistas(raiz->esq);
    printf(" - %s\n", raiz->pista);
    mostrarPistas(raiz->dir);
}

// -------------------------
// INSERIR NA TABELA HASH
// -------------------------
void inserirNaHash(char *pista, char *suspeito) {
    int pos = hash(pista);
    while (strlen(tabela[pos].pista) != 0) {
        pos = (pos + 1) % TAM_HASH;
    }
    strcpy(tabela[pos].pista, pista);
    strcpy(tabela[pos].suspeito, suspeito);
}

// -------------------------
// ENCONTRAR SUSPEITO PELA PISTA
// -------------------------
char* encontrarSuspeito(char *p) {
    int pos = hash(p);
    for (int i = 0; i < TAM_HASH; i++) {
        int idx = (pos + i) % TAM_HASH;
        if (strcmp(tabela[idx].pista, p) == 0)
            return tabela[idx].suspeito;
    }
    return NULL;
}

// -------------------------
// CONTAR PISTAS DE UM SUSPEITO
// -------------------------
int contarPistasSuspeito(PistaNode *raiz, char *suspeito) {
    if (raiz == NULL) return 0;

    int soma = 0;
    char *s = encontrarSuspeito(raiz->pista);
    if (s != NULL && strcmp(s, suspeito) == 0)
        soma = 1;

    return soma
        + contarPistasSuspeito(raiz->esq, suspeito)
        + contarPistasSuspeito(raiz->dir, suspeito);
}

// -------------------------
// JULGAMENTO FINAL
// -------------------------
void verificarSuspeitoFinal(PistaNode *arvorePistas) {
    char escolhido[40];

    printf("\n===== J U L G A M E N T O   F I N A L =====\n");
    printf("Digite o nome do suspeito que deseja acusar:\n> ");
    scanf(" %[^\n]s", escolhido);

    int qtd = contarPistasSuspeito(arvorePistas, escolhido);

    printf("\nPistas que apontam para %s: %d\n", escolhido, qtd);

    if (qtd >= 2)
        printf("\n✔ A acusação faz sentido! %s é o culpado!\n", escolhido);
    else
        printf("\n✘ Não há evidências suficientes. O caso permanece aberto...\n");
}

// -------------------------
// EXPLORAR A MANSÃO
// -------------------------
void explorarSalas(Sala *atual, PistaNode **arvorePistas) {
    char opc;

    while (atual != NULL) {
        printf("\n-----------------------------------\n");
        printf("Você está em: %s\n", atual->nome);

        // Exibir pista da sala
        if (strlen(atual->pista) > 0) {
            printf("Pista encontrada: \"%s\"\n", atual->pista);
            *arvorePistas = inserirPista(*arvorePistas, atual->pista);
        } else {
            printf("Nenhuma pista aqui...\n");
        }

        printf("\nPara onde deseja ir?\n");
        printf(" (e) Caminho da esquerda\n");
        printf(" (d) Caminho da direita\n");
        printf(" (s) Sair da mansão\n> ");
        scanf(" %c", &opc);

        if (opc == 'e')
            atual = atual->esq;
        else if (opc == 'd')
            atual = atual->dir;
        else if (opc == 's')
            return;
        else
            printf("\nComando inválido!\n");
    }

    printf("\nVocê chegou a um beco sem saída...\n");
}

// -------------------------
// MAIN - MONTA A MANSÃO
// -------------------------
int main() {
    // Inicializa tabela hash
    for (int i = 0; i < TAM_HASH; i++) {
        tabela[i].pista[0] = '\0';
    }

    // Montando mapa da mansão
    Sala *hall = criarSala("Hall de Entrada", "Pegadas de botas sujas");
    hall->esq = criarSala("Sala de Estar", "Um lenço perfumado");
    hall->dir = criarSala("Cozinha", "Uma xícara quebrada");

    hall->esq->esq = criarSala("Biblioteca", "Um bilhete amassado");
    hall->esq->dir = criarSala("Sala de Música", "");

    hall->dir->esq = criarSala("Despensa", "Um molho de chaves");
    hall->dir->dir = criarSala("Jardim", "");

    // Preenche tabela hash (pista → suspeito)
    inserirNaHash("Pegadas de botas sujas", "Sr. Victor");
    inserirNaHash("Um lenço perfumado", "Madame Alícia");
    inserirNaHash("Uma xícara quebrada", "Cozinheiro Raul");
    inserirNaHash("Um bilhete amassado", "Sr. Victor");
    inserirNaHash("Um molho de chaves", "Cozinheiro Raul");

    // BST das pistas
    PistaNode *arvorePistas = NULL;

    printf("=============================================\n");
    printf("      D E T E C T I V E   Q U E S T\n");
    printf("=============================================\n");

    // Explorar mansão
    explorarSalas(hall, &arvorePistas);

    // Exibir pistas coletadas
    printf("\n===== P I S T A S   C O L E T A D A S =====\n");
    mostrarPistas(arvorePistas);

    // Julgamento final
    verificarSuspeitoFinal(arvorePistas);

    return 0;
}
