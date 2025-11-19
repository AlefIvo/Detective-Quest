#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Sala {
    char nome[50];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

Sala* criarSala(char* nome) {
    Sala* nova = (Sala*)malloc(sizeof(Sala));
    strcpy(nova->nome, nome);
    nova->esquerda = NULL;
    nova->direita = NULL;
    return nova;
}

void explorarSalas(Sala* atual) {
    char opcao;
    
    while(atual != NULL) {
        printf("\n=== Voce esta em: %s ===\n", atual->nome);
        
        if(atual->esquerda == NULL && atual->direita == NULL) {
            printf("Nao ha mais caminhos. Exploracao encerrada.\n");
            break;
        }
        
        printf("Escolha: (e) Esquerda | (d) Direita | (s) Sair\n");
        printf("Opcao: ");
        scanf(" %c", &opcao);
        
        if(opcao == 's') {
            printf("Saindo da mansao...\n");
            break;
        }
        else if(opcao == 'e' && atual->esquerda != NULL) {
            atual = atual->esquerda;
        }
        else if(opcao == 'd' && atual->direita != NULL) {
            atual = atual->direita;
        }
        else {
            printf("Caminho invalido!\n");
        }
    }
}

int main() {
    Sala* raiz = criarSala("Hall de Entrada");
    raiz->esquerda = criarSala("Sala de Estar");
    raiz->direita = criarSala("Biblioteca");
    raiz->esquerda->esquerda = criarSala("Cozinha");
    raiz->esquerda->direita = criarSala("Quarto");
    raiz->direita->esquerda = criarSala("Escritorio");
    raiz->direita->direita = criarSala("Jardim");
    
    printf("=== DETECTIVE QUEST - EXPLORACAO DA MANSAO ===\n");
    explorarSalas(raiz);
    
    return 0;
}