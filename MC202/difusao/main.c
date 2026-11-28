#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct vertice{
    int id;
    double estado;
} vertice;

void ordenar_por_vertice(int e, int arestas[e][2]){
    // Coloca as conexões entre partindo de um mesmo vértice
    // juntas no vetor E.
}

void contar_conexões(int* E, int** V){
    // Conta até qual posição de E tenho conexões para 
    // determinado vértice e coloca o resultado em V
}

void montar_ev(int V[], vertice* E[], vertice* vertices, int e, int arestas[e][2]){
    ordenar_por_vertice(e, arestas);
    int controle = 1;
    int pos_v = 0;
    int i = 0;
    while(i<e){
        if(arestas[i][0]==controle){
            E[i]->id = arestas[i][1];
            i++;
        }
        else{
            V[pos_v] = i;
            pos_v++;
            controle++;
        }
    }
}

int main(void){
    // Número de vértices N, o número de arestas E, o número de 
    // iterações K e a distância D (maior ou igual a 1)
    int n, e, k, d;
    scanf("%d %d %d %d", &n, &e, &k, &d);
    vertice* vertices[n];
    int arestas[e][2];
    vertice *E[n]; // Vetores de adjacência
    int *V[n];

    for(int i=0; i<n; i++){
        scanf("%d %d", vertices[i]->id, vertices[i]->estado);
    }
    for(int i=0; i<e; i++){
        scanf("%d %d", arestas[i][0], arestas[i][1]);
    }
    montar_ev(V, E, vertices, e, arestas);
    return 0;
}