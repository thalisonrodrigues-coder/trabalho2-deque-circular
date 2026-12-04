#ifndef DEQUE_H
#define DEQUE_H

typedef struct Nodo{
    int chave;
    struct Nodo *prox;
}Nodo;

Nodo *insercao_Fim(Nodo *inicio, int valor);
Nodo *insercao_Inicio(Nodo *inicio, int valor);
Nodo *remocao_Inicio(Nodo *inicio);
Nodo *remocao_Fim(Nodo *inicio);
void liberar(Nodo *inicio);
void imprimir(Nodo *inicio);
int contar_Nodos(Nodo *inicio);

#endif
