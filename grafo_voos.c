#include "grafo_voos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Essa funcao serve para criar e inicializar a estrutura do grafo de voos
GrafoVoos* criar_grafo() {
    GrafoVoos* g = (GrafoVoos*)malloc(sizeof(GrafoVoos));
    g->vertices = (VetorAeroportos*)malloc(sizeof(VetorAeroportos));
    g->vertices->capacidade = 10;
    g->vertices->tamanho = 0;
    g->vertices->array = (Aeroporto*)malloc(g->vertices->capacidade * sizeof(Aeroporto));
    
    // As arestas do grafo sao representadas por uma matriz esparsa de adjacencia
    g->arestas = criar_matriz(g->vertices->capacidade, g->vertices->capacidade);
    return g;
}

// Essa funcao serve apenas para liberar a memoria alocada de um voo
void liberar_voo(void* info) {
    free(info);
}

// Essa funcao serve para limpar toda a memoria do grafo, incluindo aeroportos e a matriz de voos
void liberar_grafo(GrafoVoos* g) {
    liberar_matriz(g->arestas, liberar_voo);
    free(g->vertices->array);
    free(g->vertices);
    free(g);
}

// Essa funcao serve para buscar um aeroporto pelo codigo e retornar o seu indice no vetor.
// Retorna -1 se nao for encontrado.
int buscar_indice_aeroporto(GrafoVoos* g, const char* codigo) {
    for (int i = 0; i < g->vertices->tamanho; i++) {
        if (strcmp(g->vertices->array[i].codigo, codigo) == 0) {
            return i; // Encontrou o aeroporto, retorna a posicao dele no vetor
        }
    }
    return -1; // Nao encontrou
}

// Essa funcao serve para cadastrar um novo aeroporto no grafo
int cadastrar_aeroporto(GrafoVoos* g, const char* codigo, const char* cidade) {
    // Se o aeroporto ja estiver cadastrado, aborta retornando zero
    if (buscar_indice_aeroporto(g, codigo) != -1) {
        return 0; // Aeroporto ja existe
    }
    
    // Se o vetor de aeroportos estiver cheio, dobramos o tamanho dele e redimensionamos a matriz
    if (g->vertices->tamanho == g->vertices->capacidade) {
        g->vertices->capacidade *= 2;
        g->vertices->array = (Aeroporto*)realloc(g->vertices->array, g->vertices->capacidade * sizeof(Aeroporto));
        redimensionar_matriz(g->arestas, g->vertices->capacidade, g->vertices->capacidade);
    }
    
    // Copia o codigo e o nome da cidade para a nova posicao do vetor
    strncpy(g->vertices->array[g->vertices->tamanho].codigo, codigo, 4);
    g->vertices->array[g->vertices->tamanho].codigo[4] = '\0';
    strncpy(g->vertices->array[g->vertices->tamanho].cidade, cidade, 50);
    g->vertices->array[g->vertices->tamanho].cidade[50] = '\0';
    g->vertices->tamanho++;
    
    return 1; // Sucesso
}

// Essa funcao serve para cadastrar um voo ligando um aeroporto de origem a um de destino
int cadastrar_voo(GrafoVoos* g, int numero, const char* cod_origem, const char* cod_destino) {
    int orig = buscar_indice_aeroporto(g, cod_origem);
    int dest = buscar_indice_aeroporto(g, cod_destino);
    
    if (orig == -1 || dest == -1) return 0; // Aeroporto nao encontrado
    
    // Verifica se ja existe algum outro voo cadastrado com o mesmo numero na malha aerea
    for (int i = 0; i < g->arestas->num_linhas; i++) {
        Celula* c = g->arestas->linhas[i];
        while (c != NULL) {
            Voo* v = (Voo*)c->info;
            if (v->numero == numero) return 0; // Voo ja existe
            c = c->direita;
        }
    }
    
    // Aloca a estrutura do voo e define o numero dele
    Voo* v = (Voo*)malloc(sizeof(Voo));
    v->numero = numero;
    
    // Insere o voo na matriz esparsa na coordenada (origem, destino)
    if (!inserir_matriz(g->arestas, orig, dest, v)) {
        free(v);
        return 0; // Falha ao inserir na matriz
    }
    return 1; // Sucesso
}

// Essa funcao serve para remover um voo do sistema a partir do numero dele
int remover_voo(GrafoVoos* g, int numero) {
    // Varre toda a matriz esparsa a procura do voo com o numero especificado
    for (int i = 0; i < g->arestas->num_linhas; i++) {
        Celula* c = g->arestas->linhas[i];
        while (c != NULL) {
            Voo* v = (Voo*)c->info;
            if (v->numero == numero) {
                // Se encontrar, remove da matriz e libera a memoria associada a ele
                return remover_matriz(g->arestas, c->linha, c->coluna, liberar_voo);
            }
            c = c->direita;
        }
    }
    return 0; // Voo nao encontrado
}

// Essa funcao imprime todos os voos de saida de um determinado aeroporto de origem
void listar_voos_aeroporto(GrafoVoos* g, const char* codigo) {
    int orig = buscar_indice_aeroporto(g, codigo);
    if (orig == -1) {
        printf("Aeroporto nao encontrado.\n");
        return;
    }
    
    printf("Voos saindo de %s (%s):\n", g->vertices->array[orig].cidade, g->vertices->array[orig].codigo);
    
    // A linha correspondente ao aeroporto de origem na matriz contem todas as suas conexoes de saida
    Celula* c = g->arestas->linhas[orig];
    int count = 0;
    while (c != NULL) {
        Voo* v = (Voo*)c->info;
        int dest = c->coluna;
        printf("  - Voo %d para %s (%s)\n", v->numero, g->vertices->array[dest].cidade, g->vertices->array[dest].codigo);
        c = c->direita;
        count++;
    }
    if (count == 0) {
        printf("  Nenhum voo cadastrado saindo deste aeroporto.\n");
    }
}

// DFS recursiva que percorre o grafo procurando caminhos entre dois pontos
void dfs_trajetos(GrafoVoos* g, int atual, int destino, int* visitados, int* caminho, int tam_caminho, int* encontrou) {
    visitados[atual] = 1;          // Marca o aeroporto atual como visitado para evitar loops infinitos
    caminho[tam_caminho] = atual;  // Salva o aeroporto atual na lista do caminho percorrido ate agora
    tam_caminho++;
    
    // Se chegamos no aeroporto de destino, mostramos o trajeto completo
    if (atual == destino) {
        *encontrou = 1;
        printf("  Trajeto: ");
        for (int i = 0; i < tam_caminho; i++) {
            printf("%s", g->vertices->array[caminho[i]].codigo);
            if (i < tam_caminho - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        // Se ainda nao chegamos, continua a busca recursiva para cada aeroporto conectado (vizinho)
        Celula* c = g->arestas->linhas[atual];
        while (c != NULL) {
            if (!visitados[c->coluna]) {
                dfs_trajetos(g, c->coluna, destino, visitados, caminho, tam_caminho, encontrou);
            }
            c = c->direita;
        }
    }
    
    visitados[atual] = 0; // Desmarca o aeroporto (backtracking) para permitir encontrar outros trajetos alternativos
}

// Essa funcao serve para listar todas as rotas/caminhos possiveis de voos entre dois aeroportos
void listar_trajetos(GrafoVoos* g, const char* cod_origem, const char* cod_destino) {
    int orig = buscar_indice_aeroporto(g, cod_origem);
    int dest = buscar_indice_aeroporto(g, cod_destino);
    
    if (orig == -1 || dest == -1) {
        printf("Aeroporto de origem ou destino nao encontrado.\n");
        return;
    }
    
    // Aloca vetores auxiliares temporarios para rastrear quais aeroportos ja foram visitados e o caminho percorrido
    int* visitados = (int*)calloc(g->vertices->tamanho, sizeof(int));
    int* caminho = (int*)malloc(g->vertices->tamanho * sizeof(int));
    int encontrou = 0;
    
    printf("Trajetos possiveis de %s para %s:\n", cod_origem, cod_destino);
    dfs_trajetos(g, orig, dest, visitados, caminho, 0, &encontrou);
    
    if (!encontrou) {
        printf("  Nenhum trajeto encontrado.\n");
    }
    
    // Libera a memoria dos vetores auxiliares
    free(visitados);
    free(caminho);
}
