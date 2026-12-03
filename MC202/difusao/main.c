#include<stdio.h>
#include<stdlib.h>
#include<math.h>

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

void montar_ev(int V[], vertice E[], int e, int arestas[e][2], int n){
    ordenar_por_vertice(e, arestas);
    int controle = 0;
    int pos_v=0;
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
    // Para preencher as últimas posições, caso os últimos vértices não tenham arestas
    while(pos_v < n){
        V[pos_v] = e;
        pos_v++;
    }
}

// Versão com recursão (ideia inicial - que talvez eu tenha ficado com dó de apagar)
/*
void difundir_vertice(int V[], vertice vertices[], vertice E[], int posicao_v, int D, int distancia,
    double* soma_valores, int* quantidade_valores, int fila[]){
    // Checando se o vértice ainda não foi visitado
    if(vertices[posicao_v].marcado == 0){
        (*soma_valores) = (*soma_valores) + vertices[posicao_v].estado;
        (*quantidade_valores)++;
        fila[0]++;
        fila[fila[0]] = posicao_v;
    }
    else if(vertices[posicao_v].marcado > D){
        return;
    }
    vertices[posicao_v].marcado = D+1;

    // Se D for igual a zero, o valor do próprio vértice já foi somado no primeiro if
    if(D==0){
        return;
    }

    int inicio = (posicao_v!=0) ? V[posicao_v-1] : 0;
    for(int i = inicio; i<V[posicao_v]; i++){
        difundir_vertice(V, vertices, E, E[i].id, D-1, distancia, soma_valores, quantidade_valores, fila);
    }
}
    */

// Versão sem recursão parecida com a BFS do slide
void difundir_vertice(int V[], vertice vertices[], vertice E[], int posicao_v, int D,
    double* soma_valores, int* quantidade_valores, int fila[]){

    vertices[posicao_v].marcado = 1;
    (*soma_valores) = (*soma_valores) + vertices[posicao_v].estado;
    (*quantidade_valores)++;
    fila[0]++;
    fila[fila[0]] = posicao_v;

    int frente = 1;
    while(frente <= fila[0]){
        int u = fila[frente];
        frente++;

        if(vertices[u].marcado > D){
            break;
        }

        int inicio = (u!=0) ? V[u-1] : 0;
        for(int i = inicio; i<V[u]; i++){
            int v = E[i].id;
            if(vertices[v].marcado == 0){
                vertices[v].marcado = vertices[u].marcado + 1;
                (*soma_valores) = (*soma_valores) + vertices[v].estado;
                (*quantidade_valores)++;
                fila[0]++;
                fila[fila[0]] = v;
            }
        }
    }
}

void desmarcar(vertice vertices[], int fila[]){
    for(int i=1; i<=fila[0]; i++){
        vertices[fila[i]].marcado = 0;
    }
}

double difusao(int V[], vertice vertices[], vertice E[], int D, int n){
    // Em cada iteração i, o novo estado de cada vértice v será a média 
    // aritmética dos estados de todos os vértices que estão a uma distância
    //  menor ou igual a D de v na iteração i-1 (incluindo o próprio v).
    double copia_e[n];

    double maior = 0;
    double valor;
    // Primeira posição da fila guarda até que posição há registros
    int fila[n+1];

    for(int i=0; i<n; i++){
        double soma_valores = 0;
        int quantidade_valores = 0;
        fila[0] = 0;
        difundir_vertice(V, vertices, E, i, D, &soma_valores, &quantidade_valores, fila);
        valor = soma_valores/quantidade_valores;
        copia_e[i] = valor;
        desmarcar(vertices, fila);

        double mudanca = valor - vertices[i].estado;
        mudanca = sqrt(pow(mudanca, 2));
        if(mudanca>maior)
            maior = mudanca;
    }
    // Só os ids de E foram usados e, por isso, não é necessário fazer isso nele também
    for(int k=0; k<n; k++){
        vertices[k].estado = copia_e[k];
    }
    return maior;
}

int main(void){
    // Número de vértices N, o número de arestas E, o número de 
    // iterações K e a distância D (maior ou igual a 1)
    int n, e, k, d;
    scanf("%d %d %d %d", &n, &e, &k, &d);

    vertice vertices[n];
    int arestas[2*e+1][2];
    int V[n+1];
    vertice E[2*e+1];

    for (int i = 0; i < n; i++){
        scanf("%d %lf", &vertices[i].id, &vertices[i].estado);
        vertices[i].marcado = 0;
    }

    for (int i = 0; i < e; i++){
        int a, b;
        scanf("%d %d", &a, &b);
        arestas[2*i][0] = a; 
        arestas[2*i][1] = b;

        arestas[2*i+1][0] = b; 
        arestas[2*i+1][1] = a;
    }

    // Como o grafo não é orientado, o tamanho de arestas (e consequentemente
    // de E) é 2*e
    montar_ev(V, E, 2*e, arestas, n);

    int contador = 0;
    // O programa deverá executar K iterações de difusão.
    for(int i=0; i<k; i++){
        double maior = difusao(V, vertices, E, d, n);
        contador++;
        if(maior < 0.0001){
            break;
        }
    }

    for(int i=0; i<n; i++){
        printf("Vertice %d: %.2f\n", i, vertices[i].estado);
    }
    printf("Iteracoes: %d\n", contador);
    return 0;
}