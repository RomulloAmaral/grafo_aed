#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

static int encontrarIndiceCidade(Grafo* g, const char* nome) {
    for (int i = 0; i < g->numVertices; i++) {
        if (strcmp(g->cidades[i].nome, nome) == 0)
            return i;
    }
    return -1;
}

void inicializarGrafo(Grafo* g) {
    g->numVertices = 0;
    g->numArestas = 0;
}

int adicionarCidade(Grafo* g, const char* nome) {
    if (g->numVertices >= MAX_CIDADES) return -1;
    strcpy(g->cidades[g->numVertices].nome, nome);
    g->cidades[g->numVertices].listaArestas = NULL;
    return g->numVertices++;
}

void inserirAresta(Grafo* g, const char* origem, const char* destino, int distancia) {
    int iOrigem = encontrarIndiceCidade(g, origem);
    int iDestino = encontrarIndiceCidade(g, destino);

    if (iOrigem == -1) iOrigem = adicionarCidade(g, origem);
    if (iDestino == -1) iDestino = adicionarCidade(g, destino);

    Aresta* nova = (Aresta*) malloc(sizeof(Aresta));
    nova->destino = iDestino;
    nova->distancia = distancia;
    nova->prox = g->cidades[iOrigem].listaArestas;
    g->cidades[iOrigem].listaArestas = nova;

    g->numArestas++;
}

void removerAresta(Grafo* g, const char* origem, const char* destino) {
    int iOrigem = encontrarIndiceCidade(g, origem);
    int iDestino = encontrarIndiceCidade(g, destino);

    if (iOrigem == -1 || iDestino == -1) return;

    Aresta* atual = g->cidades[iOrigem].listaArestas;
    Aresta* anterior = NULL;

    while (atual != NULL) {
        if (atual->destino == iDestino) {
            if (anterior == NULL)
                g->cidades[iOrigem].listaArestas = atual->prox;
            else
                anterior->prox = atual->prox;

            free(atual);
            g->numArestas--;
            return;
        }
        anterior = atual;
        atual = atual->prox;
    }
}

void imprimirGrafo(Grafo* g) {
    for (int i = 0; i < g->numVertices; i++) {
        printf("%s -> ", g->cidades[i].nome);
        Aresta* a = g->cidades[i].listaArestas;
        while (a != NULL) {
            printf("%s (%dkm)  ", g->cidades[a->destino].nome, a->distancia);
            a = a->prox;
        }
        printf("\n");
    }
}

int verificarRodovia(Grafo* g, const char* origem, const char* destino) {
    int iOrigem = encontrarIndiceCidade(g, origem);
    int iDestino = encontrarIndiceCidade(g, destino);
    if (iOrigem == -1 || iDestino == -1) return -1;

    Aresta* a = g->cidades[iOrigem].listaArestas;
    while (a != NULL) {
        if (a->destino == iDestino) return a->distancia;
        a = a->prox;
    }
    return -1;
}

void listarCidades100(Grafo* g, const char* cidade) {
    int i = encontrarIndiceCidade(g, cidade);
    if (i == -1) return;

    Aresta* a = g->cidades[i].listaArestas;
    while (a != NULL) {
        if (a->distancia <= 100) {
            printf("%s (%dkm)\n", g->cidades[a->destino].nome, a->distancia);
        }
        a = a->prox;
    }
}

static int dfsVisita(Grafo* g, int v, int* visitado, int* pilha) {
    visitado[v] = 1;
    pilha[v] = 1;

    Aresta* a = g->cidades[v].listaArestas;
    while (a != NULL) {
        if (!visitado[a->destino]) {
            if (dfsVisita(g, a->destino, visitado, pilha))
                return 1;
        } else if (pilha[a->destino])
            return 1;
        a = a->prox;
    }

    pilha[v] = 0;
    return 0;
}

int grafoEhAciclico(Grafo* g) {
    int visitado[MAX_CIDADES] = {0};
    int pilha[MAX_CIDADES] = {0};

    for (int i = 0; i < g->numVertices; i++) {
        if (!visitado[i]) {
            if (dfsVisita(g, i, visitado, pilha))
                return 0;
        }
    }
    return 1;
}
