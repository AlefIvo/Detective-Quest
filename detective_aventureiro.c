#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void exibirPistas(NoPista* raiz) {
    if(raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}

void explorarComPistas(Sala* atual, NoPista** arvore) {
    char opcao;
    
    while(atual != NULL) {
        printf("\n=== Voce esta em: %s ===\n", atual->nome);
        
        if(strlen(atual->pista) > 0) {
            printf("PISTA ENCONTRADA: %s\n", atual->pista);
            *arvore = inserirPista(*arvore, atual->pista);
        }
        
        if(atual->esquerda == NULL && atual->direita == NULL) {
            printf("Nao ha mais caminhos.\n");
            break;
        }
        
        printf("Escolha: (e) Esquerda | (d) Direita | (s) Sair\n");
        printf("Opcao: ");
        scanf(" %c", &opcao);
        
        if(opcao == 's') break;
        else if(opcao == 'e' && atual->esquerda != NULL)
            atual = atual->esquerda;
        else if(opcao == 'd' && atual->direita != NULL)
            atual = atual->direita;
        else
            printf("Caminho invalido!\n");
    }
}

int main() {
    Sala* raiz = criarSala("Hall de Entrada", "");
    raiz->esquerda = criarSala("Sala de Estar", "Pegadas de lama");
    raiz->direita = criarSala("Biblioteca", "Livro rasgado");
    raiz->esquerda->esquerda = criarSala("Cozinha", "Faca suja");
    raiz->esquerda->direita = criarSala("Quarto", "Travesseiro manchado");
    raiz->direita->esquerda = criarSala("Escritorio", "Carta anonima");
    raiz->direita->direita = criarSala("Jardim", "");
    
    NoPista* pistas = NULL;
    
    printf("=== DETECTIVE QUEST - COLETA DE PISTAS ===\n");
    explorarComPistas(raiz, &pistas);
    
    printf("\n=== PISTAS COLETADAS (em ordem) ===\n");
    exibirPistas(pistas);
    
    return 0;
}