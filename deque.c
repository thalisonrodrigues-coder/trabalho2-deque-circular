#include <stdio.h>
#include <stdlib.h>
#include "deque.h"

Nodo *insercao_Fim(Nodo *inicio, int valor){
    Nodo *novo = (Nodo*) malloc(sizeof(Nodo));
    if(!novo) return inicio;
    novo->chave = valor;

    if(inicio == NULL){
        novo->prox = novo;
        return novo;
    }

    Nodo *atual = inicio;
    while(atual->prox != inicio){
        atual = atual->prox;
    }

    atual->prox = novo;
    novo->prox = inicio;
    return inicio;
}

Nodo *insercao_Inicio(Nodo *inicio, int valor){
    Nodo *novo = (Nodo*) malloc(sizeof(Nodo));
    if(!novo) return inicio;
    novo->chave = valor;

    if(inicio == NULL){
        novo->prox = novo;
        return novo;
    }

    Nodo *atual = inicio;
    while(atual->prox != inicio){
        atual = atual->prox;
    }

    novo->prox = inicio;
    atual->prox = novo;
    return novo;
}

Nodo *remocao_Inicio(Nodo *inicio){
    if(inicio == NULL){
        printf("Esta vazia! Insira um valor.\n");
        return NULL;
    }

    if(inicio->prox == inicio){
        free(inicio);
        return NULL;
    }

    Nodo *ultimo = inicio;
    while(ultimo->prox != inicio){
        ultimo = ultimo->prox;
    }

    Nodo *remover = inicio;
    inicio = inicio->prox;
    ultimo->prox = inicio;
    free(remover);

    return inicio;
}

Nodo *remocao_Fim(Nodo *inicio){
    if(inicio == NULL){
        printf("Esta vazia! Insira um valor.\n");
        return NULL;
    }

    if(inicio->prox == inicio){
        free(inicio);
        return NULL;
    }

    Nodo *penultimo = inicio;
    while(penultimo->prox->prox != inicio){
        penultimo = penultimo->prox;
    }

    Nodo *remover = penultimo->prox;
    penultimo->prox = inicio;
    free(remover);

    return inicio;
}

void liberar(Nodo *inicio){
    if(inicio == NULL){
        return;
    }

    printf("\nLiberando memoria...\n");

    Nodo *atual = inicio->prox;
    while(atual != inicio){
        Nodo *aux = atual;
        atual = atual->prox;
        free(aux);
    }
    free(inicio);
}

void imprimir(Nodo *inicio){
    if(inicio == NULL){
        printf("Lista vazia.\n");
        return;
    }

    Nodo *atual = inicio;
    do{
        printf("%d -> ", atual->chave);
        atual = atual->prox;
    }while(atual != inicio);
    printf("(volta ao %d)\n", inicio->chave);
}

int contar_Nodos(Nodo *inicio){
    if(inicio == NULL) return 0;
    int qtd = 0;
    Nodo *atual = inicio;
    do{
        qtd++;
        atual = atual->prox;
    }while(atual != inicio);
    return qtd;
}
