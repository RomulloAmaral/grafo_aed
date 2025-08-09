#ifndef GRAFO_H
#define GRAFO_H

#define MAX_CIDADES 100

typedef struct Aresta {
    int destino;
    int distancia;
    struct Aresta* prox;
} Aresta;

typedef struct Vertice {
    char nome[100];
    Aresta* listaArestas;
} Vertice;

typedef struct Grafo {
    int numVertices;
    int numArestas;
    Vertice cidades[MAX_CIDADES];
} Grafo;

void inicializarGrafo(Grafo* g);
int adicionarCidade(Grafo* g, const char* nome);
void inserirAresta(Grafo* g, const char* origem, const char* destino, int distancia);
void removerAresta(Grafo* g, const char* origem, const char* destino);
void imprimirGrafo(Grafo* g);
int verificarRodovia(Grafo* g, const char* origem, const char* destino);
void listarCidades100(Grafo* g, const char* cidade);
int grafoEhAciclico(Grafo* g);

#endif
