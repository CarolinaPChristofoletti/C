#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct vertice{
    int id;
    double estado;
} vertice;

typedef struct aresta{
    int vertice1;
    int vertice2;
} aresta;

void ordenar_por_vertice(int* E){
    // Coloca as conexões entre partindo de um mesmo vértice
    // juntas no vetor E.
}

void contar_conexões(int* E, int** V){
    // Conta até qual posição de E tenho conexões para 
    // determinado vértice e coloca o resultado em V
}



int main(void){
    // Número de vértices N, o número de arestas E, o número de 
    // iterações K e a distância D (maior ou igual a 1)
    int n, e, k, d;
    scanf("%d %d %d %d", &n, &e, &k, &d);
    vertice* V[n];
    aresta* E[e]; // Vetores de adjacência
    return 0;
}