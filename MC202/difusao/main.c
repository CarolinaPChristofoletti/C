#include<stdio.h>
#include<stdlib.h>

typedef struct vertice{
    int id;
    double estado;
    int marcado;
} vertice;

static int cmp_origem(const void *a, const void *b) {
    int x = ((const int *)a)[0];
    int y = ((const int *)b)[0];
    return (x > y) - (x < y);
}

void ordenar_por_vertice(int e, int arestas[e][2]){
    // Coloca as conexões entre partindo de um mesmo vértice
    // juntas no vetor E.
    qsort(arestas, e, sizeof arestas[0], cmp_origem);

}

void montar_ev(int V[], vertice E[], int e, int arestas[e][2]){
    ordenar_por_vertice(e, arestas);
    int controle = 1;
    int pos_v = 0;
    int i = 0;
    while(i<e){
        if(arestas[i][0]==controle){
            E[i].id = arestas[i][1];
            i++;
        }
        else{
            V[pos_v] = i;
            pos_v++;
            controle++;
        }
    }
}

void difundir_vertice(int V[], vertice vertices[], vertice E[], int posicao_v, int D, int distancia, int* soma_valores, int* quantidade_valores){
    if(D==0){
        if(vertices[posicao_v].marcado == 0){
            (*soma_valores) = (*soma_valores) + vertices[posicao_v].estado;
            vertices[posicao_v].marcado = 1;
            (*quantidade_valores)++;
        }
        return;
    }

    else if(D == 1){
        if(posicao_v!=0){
            for(int i = V[posicao_v-1]+1; i<=V[posicao_v]; i++){
                if(vertices[E[i].id].marcado == 0){
                    (*soma_valores) = (*soma_valores) + E[i].estado;
                    (*quantidade_valores)++;
                    vertices[E[i].id].marcado = 1;
                }
            }
        }
        else{
            for(int i = 0;  i<=V[posicao_v]; i++){
                if(vertices[E[i].id].marcado == 0){
                (*soma_valores) = (*soma_valores) + E[i].estado;
                (*quantidade_valores)++;
                vertices[E[i].id].marcado = 1;
                }
            }
        }
        D--;
        difundir_vertice(V, vertices, E, posicao_v, D, distancia, soma_valores, quantidade_valores);
    }
    else{
        if(posicao_v!=0){
            for(int i = V[posicao_v-1]+1; i<=V[posicao_v]; i++){
                if(vertices[E[i].id].marcado == 0){
                    D--;
                    difundir_vertice(V, vertices, E, E[i].id, D, distancia, soma_valores, quantidade_valores);
                }
            }
        }
        else{
            for(int i = 0; i<=V[posicao_v]; i++){
                if(vertices[E[i].id].marcado == 0){
                    D--;
                    difundir_vertice(V, vertices, E, E[i].id, D, distancia, soma_valores, quantidade_valores);
                }
            }
        }
    }
}

void desmarcar(vertice vertices[], int n){
    for(int i=0; i<n; i++){
        vertices[i].marcado = 0;
    }
}

void difusao(int V[], vertice vertices[], vertice E[], int D, int e, int n){
    // Em cada iteração i, o novo estado de cada vértice v será a média 
    // aritmética dos estados de todos os vértices que estão a uma distância
    //  menor ou igual a D de v na iteração i-1 (incluindo o próprio v).
    vertice copia_e[e];
    for(int i=0; i<e; i++){
        copia_e[i] = E[i];
    }  

    double soma_valores = 0;
    int quantidade_valores = 0; 

    int distancia = 0;
    int valor;

    for(int i=0; i<n; i++){
        difundir_vertice(V, vertices, E, i, D, distancia, &soma_valores, &quantidade_valores);
        valor = soma_valores/quantidade_valores;
        for(int k=0; k++; k<e){
            if(copia_e[k].id == i){
                copia_e[k].estado = valor;
            }
        }
    }
    for(int k=0; k<e; k++){
        E[k] = copia_e[k];
    }
    desmarcar(vertices, n);
}

int main(void){
    // Número de vértices N, o número de arestas E, o número de 
    // iterações K e a distância D (maior ou igual a 1)
    int n, e, k, d;
    scanf("%d %d %d %d", &n, &e, &k, &d);

    vertice vertices[n];
    int arestas[e][2];
    int V[n+1];
    vertice E[e];

    for (int i = 0; i < n; i++){
        scanf("%d %lf", &vertices[i].id, &vertices[i].estado);
        vertices[i].marcado = 0;
    }
    for (int i = 0; i < e; i++)
        scanf("%d %d", &arestas[i][0], &arestas[i][1]);

    montar_ev(V, E, e, arestas);

    // O programa deverá executar K iterações de difusão.
    for(int i=0; i<k; i++){
        difusao(V, vertices, E, d, e, n);
    }

    for(int i=0; i<n; i++){
        printf("Vertice %d: %ld\n", i, vertices[i].estado);
    }
    return 0;
}