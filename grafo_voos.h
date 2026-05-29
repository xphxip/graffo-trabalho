#ifndef GRAFO_VOOS_H
#define GRAFO_VOOS_H

#include "matriz_esparsa.h"

typedef struct {
    char codigo[5];
    char cidade[51];
} Aeroporto;

typedef struct {
    Aeroporto* array;
    int tamanho;
    int capacidade;
} VetorAeroportos;

typedef struct {
    VetorAeroportos* vertices;
    MatrizEsparsa* arestas;
} GrafoVoos;

typedef struct {
    int numero;
} Voo;

GrafoVoos* criar_grafo();
void liberar_grafo(GrafoVoos* g);

int cadastrar_aeroporto(GrafoVoos* g, const char* codigo, const char* cidade);
int cadastrar_voo(GrafoVoos* g, int numero, const char* cod_origem, const char* cod_destino);
int remover_voo(GrafoVoos* g, int numero);
void listar_voos_aeroporto(GrafoVoos* g, const char* codigo);
void listar_trajetos(GrafoVoos* g, const char* cod_origem, const char* cod_destino);

#endif
