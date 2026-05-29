#include "grafo_voos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GrafoVoos* criar_grafo() {
    GrafoVoos* g = (GrafoVoos*)malloc(sizeof(GrafoVoos));
    g->vertices = (VetorAeroportos*)malloc(sizeof(VetorAeroportos));
    g->vertices->capacidade = 10;
    g->vertices->tamanho = 0;
    g->vertices->array = (Aeroporto*)malloc(g->vertices->capacidade * sizeof(Aeroporto));
    
    g->arestas = criar_matriz(g->vertices->capacidade, g->vertices->capacidade);
    return g;
}

void liberar_voo(void* info) {
    free(info);
}

void liberar_grafo(GrafoVoos* g) {
    liberar_matriz(g->arestas, liberar_voo);
    free(g->vertices->array);
    free(g->vertices);
    free(g);
}

int buscar_indice_aeroporto(GrafoVoos* g, const char* codigo) {
    for (int i = 0; i < g->vertices->tamanho; i++) {
        if (strcmp(g->vertices->array[i].codigo, codigo) == 0) {
            return i;
        }
    }
    return -1;
}

int cadastrar_aeroporto(GrafoVoos* g, const char* codigo, const char* cidade) {
    if (buscar_indice_aeroporto(g, codigo) != -1) {
        return 0; // Aeroporto ja existe
    }
    
    if (g->vertices->tamanho == g->vertices->capacidade) {
        g->vertices->capacidade *= 2;
        g->vertices->array = (Aeroporto*)realloc(g->vertices->array, g->vertices->capacidade * sizeof(Aeroporto));
        redimensionar_matriz(g->arestas, g->vertices->capacidade, g->vertices->capacidade);
    }
    
    strncpy(g->vertices->array[g->vertices->tamanho].codigo, codigo, 4);
    g->vertices->array[g->vertices->tamanho].codigo[4] = '\0';
    strncpy(g->vertices->array[g->vertices->tamanho].cidade, cidade, 50);
    g->vertices->array[g->vertices->tamanho].cidade[50] = '\0';
    g->vertices->tamanho++;
    
    return 1;
}

int cadastrar_voo(GrafoVoos* g, int numero, const char* cod_origem, const char* cod_destino) {
    int orig = buscar_indice_aeroporto(g, cod_origem);
    int dest = buscar_indice_aeroporto(g, cod_destino);
    
    if (orig == -1 || dest == -1) return 0; // Aeroporto nao encontrado
    
    // Verifica se numero do voo ja existe
    for (int i = 0; i < g->arestas->num_linhas; i++) {
        Celula* c = g->arestas->linhas[i];
        while (c != NULL) {
            Voo* v = (Voo*)c->info;
            if (v->numero == numero) return 0; // Voo ja existe
            c = c->direita;
        }
    }
    
    Voo* v = (Voo*)malloc(sizeof(Voo));
    v->numero = numero;
    
    if (!inserir_matriz(g->arestas, orig, dest, v)) {
        free(v);
        return 0; // Falha ao inserir (rota ja possui voo nesta matriz simples)
    }
    return 1;
}

int remover_voo(GrafoVoos* g, int numero) {
    for (int i = 0; i < g->arestas->num_linhas; i++) {
        Celula* c = g->arestas->linhas[i];
        while (c != NULL) {
            Voo* v = (Voo*)c->info;
            if (v->numero == numero) {
                return remover_matriz(g->arestas, c->linha, c->coluna, liberar_voo);
            }
            c = c->direita;
        }
    }
    return 0; // Voo nao encontrado
}

void listar_voos_aeroporto(GrafoVoos* g, const char* codigo) {
    int orig = buscar_indice_aeroporto(g, codigo);
    if (orig == -1) {
        printf("Aeroporto nao encontrado.\n");
        return;
    }
    
    printf("Voos saindo de %s (%s):\n", g->vertices->array[orig].cidade, g->vertices->array[orig].codigo);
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

void dfs_trajetos(GrafoVoos* g, int atual, int destino, int* visitados, int* caminho, int tam_caminho, int* encontrou) {
    visitados[atual] = 1;
    caminho[tam_caminho] = atual;
    tam_caminho++;
    
    if (atual == destino) {
        *encontrou = 1;
        printf("  Trajeto: ");
        for (int i = 0; i < tam_caminho; i++) {
            printf("%s", g->vertices->array[caminho[i]].codigo);
            if (i < tam_caminho - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        Celula* c = g->arestas->linhas[atual];
        while (c != NULL) {
            if (!visitados[c->coluna]) {
                dfs_trajetos(g, c->coluna, destino, visitados, caminho, tam_caminho, encontrou);
            }
            c = c->direita;
        }
    }
    
    visitados[atual] = 0; // Backtracking para encontrar todos os caminhos
}

void listar_trajetos(GrafoVoos* g, const char* cod_origem, const char* cod_destino) {
    int orig = buscar_indice_aeroporto(g, cod_origem);
    int dest = buscar_indice_aeroporto(g, cod_destino);
    
    if (orig == -1 || dest == -1) {
        printf("Aeroporto de origem ou destino nao encontrado.\n");
        return;
    }
    
    int* visitados = (int*)calloc(g->vertices->tamanho, sizeof(int));
    int* caminho = (int*)malloc(g->vertices->tamanho * sizeof(int));
    int encontrou = 0;
    
    printf("Trajetos possiveis de %s para %s:\n", cod_origem, cod_destino);
    dfs_trajetos(g, orig, dest, visitados, caminho, 0, &encontrou);
    
    if (!encontrou) {
        printf("  Nenhum trajeto encontrado.\n");
    }
    
    free(visitados);
    free(caminho);
}
