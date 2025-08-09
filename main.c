#include <stdio.h>
#include <string.h>
#include "grafo.h"

int main() {
    Grafo g;
    inicializarGrafo(&g);

    int opcao;
    char origem[100], destino[100];
    int distancia;

    do {
        printf("\nMenu:\n");
        printf("1. Inserir aresta\n");
        printf("2. Remover aresta\n");
        printf("3. Imprimir grafo\n");
        printf("4. Verificar rodovia entre cidades\n");
        printf("5. Listar cidades até 100km\n");
        printf("6. Verificar se é acíclico\n");
        printf("7. Sair\n");
        scanf("%d", &opcao);

        if(opcao==1){
            printf("Origem: ");
            scanf("%s", origem);
            printf("Destino: ");
            scanf("%s", destino);
            printf("Distancia (km): ");
            scanf("%d", &distancia);
            inserirAresta(&g, origem, destino, distancia);
        }else if(opcao==2){
            printf("Origem: ");
            scanf("%s", origem);
            printf("Destino: ");
            scanf("%s", destino);
            removerAresta(&g, origem, destino);
        }else if(opcao==3){
            imprimirGrafo(&g);
        }else if(opcao==4){
            printf("Origem: ");
            scanf("%s", origem);
            printf("Destino: ");
            scanf("%s", destino);
            distancia = verificarRodovia(&g, origem, destino);
            if (distancia != -1)
                printf("Rodovia existe: %dkm\n", distancia);
            else
                printf("Rodovia não encontrada\n");
        }else if(opcao==5){
            printf("Cidade: ");
            scanf("%s", origem);
            listarCidades100(&g, origem);
        }else if(opcao==6){
            if (grafoEhAciclico(&g))
                printf("O grafo é acíclico\n");
            else
                printf("O grafo possui ciclo(s)\n");
        }else if(opcao==7){
            return 0;
        }
    } while(1);
}
