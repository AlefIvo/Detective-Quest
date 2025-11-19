#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 10

typedef struct Sala {
    char nome[50];
    char pista[100];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

typedef struct NoPista {
    char pista[100];
    struct NoPista* esquerda;
    struct NoPista* direita;
} NoPista;

typedef struct NoHash {
    char pista[100];
    char suspeito[50];
    struct NoHash* prox;
} NoHash;

NoHash* tabelaHash[TAM_HASH];

Sala* criarSala(char* nome, char* pista) {
    Sala* nova = (Sala*)malloc(sizeof(Sala));
    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);
    nova->esquerda = NULL;
    nova->direita = NULL;
    return nova;
}

NoPista* inserirPista(NoPista* raiz, char* pista) {
    if(raiz == NULL) {
        NoPista* novo = (NoPista*)malloc(sizeof(NoPista));
        strcpy(novo->pista, pista);
        novo->esquerda = NULL;
        novo->direita = NULL;
        return novo;
    }
    
    if(strcmp(pista, raiz->pista) < 0)
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    else if(strcmp(pista, raiz->pista) > 0)
        raiz->direita = inserirPista(raiz->direita, pista);
    
    return raiz;
}

int funcaoHash(char* str) {
    int soma = 0;
    for(int i = 0; str[i] != '\0'; i++)
        soma += str[i];
    return soma % TAM_HASH;
}

void inserirHash(char* pista, char* suspeito) {
    int indice = funcaoHash(pista);
    NoHash* novo = (NoHash*)malloc(sizeof(NoHash));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->prox = tabelaHash[indice];
    tabelaHash[indice] = novo;
}

char* buscarSuspeito(char* pista) {
    int indice = funcaoHash(pista);
    NoHash* atual = tabelaHash[indice];
    
    while(atual != NULL) {
        if(strcmp(atual->pista, pista) == 0)
            return atual->suspeito;
        atual = atual->prox;
    }
    return NULL;
}

int contarPistasSuspeito(NoPista* raiz, char* suspeito) {
    if(raiz == NULL) return 0;
    
    int count = 0;
    char* s = buscarSuspeito(raiz->pista);
    if(s != NULL && strcmp(s, suspeito) == 0)
        count = 1;
    
    return count + contarPistasSuspeito(raiz->esquerda, suspeito) + 
           contarPistasSuspeito(raiz->direita, suspeito);
}

void exibirPistas(NoPista* raiz) {
    if(raiz != NULL) {
        exibirPistas(raiz->esquerda);
        char* s = buscarSuspeito(raiz->pista);
        printf("- %s [Suspeito: %s]\n", raiz->pista, s ? s : "Desconhecido");
        exibirPistas(raiz->direita);
    }
}

void explorar(Sala* atual, NoPista** arvore) {
    char opcao;
    
    while(atual != NULL) {
        printf("\n=== Voce esta em: %s ===\n", atual->nome);
        
        if(strlen(atual->pista) > 0) {
            printf("PISTA: %s\n", atual->pista);
            *arvore = inserirPista(*arvore, atual->pista);
        }
        
        if(atual->esquerda == NULL && atual->direita == NULL) {
            printf("Fim da exploracao.\n");
            break;
        }
        
        printf("(e) Esquerda | (d) Direita | (s) Sair: ");
        scanf(" %c", &opcao);
        
        if(opcao == 's') break;
        else if(opcao == 'e' && atual->esquerda) atual = atual->esquerda;
        else if(opcao == 'd' && atual->direita) atual = atual->direita;
        else printf("Invalido!\n");
    }
}

int main() {
    for(int i = 0; i < TAM_HASH; i++)
        tabelaHash[i] = NULL;
    
    inserirHash("Pegadas de lama", "Jardineiro");
    inserirHash("Livro rasgado", "Bibliotecaria");
    inserirHash("Faca suja", "Cozinheiro");
    inserirHash("Travesseiro manchado", "Mordomo");
    inserirHash("Carta anonima", "Mordomo");
    
    Sala* raiz = criarSala("Hall de Entrada", "");
    raiz->esquerda = criarSala("Sala de Estar", "Pegadas de lama");
    raiz->direita = criarSala("Biblioteca", "Livro rasgado");
    raiz->esquerda->esquerda = criarSala("Cozinha", "Faca suja");
    raiz->esquerda->direita = criarSala("Quarto", "Travesseiro manchado");
    raiz->direita->esquerda = criarSala("Escritorio", "Carta anonima");
    raiz->direita->direita = criarSala("Jardim", "");
    
    NoPista* pistas = NULL;
    
    printf("=== DETECTIVE QUEST - INVESTIGACAO FINAL ===\n");
    explorar(raiz, &pistas);
    
    printf("\n=== PISTAS E SUSPEITOS ===\n");
    exibirPistas(pistas);
    
    char acusado[50];
    printf("\nQuem e o culpado? ");
    scanf("%s", acusado);
    
    int count = contarPistasSuspeito(pistas, acusado);
    printf("\nPistas contra %s: %d\n", acusado, count);
    
    if(count >= 2)
        printf("CASO RESOLVIDO! %s e o culpado!\n", acusado);
    else
        printf("Evidencias insuficientes.\n");
    
    return 0;
}