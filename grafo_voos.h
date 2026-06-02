#ifndef GRAFO_VOOS_H
#define GRAFO_VOOS_H

#include "matriz_esparsa.h"

// Aeroporto guarda os dados de um aeroporto: seu codigo IATA de 3 letras e o nome da cidade.
typedef struct {
    char codigo[5];     // Codigo identificador (ex: "BSB", "GRU")
    char cidade[51];    // Nome da cidade onde fica o aeroporto (ex: "Brasilia", "Sao Paulo")
} Aeroporto;

// VetorAeroportos serve para guardar a lista de todos os aeroportos cadastrados de forma dinamica (redimensionavel).
typedef struct {
    Aeroporto* array;   // Vetor que guarda os aeroportos em si
    int tamanho;        // Quantidade de aeroportos atualmente cadastrados
    int capacidade;     // Capacidade maxima atual de aeroportos no vetor antes de redimensionar
} VetorAeroportos;

// GrafoVoos representa a malha aerea. Os vertices sao os aeroportos e as arestas sao os voos.
typedef struct {
    VetorAeroportos* vertices; // Lista de aeroportos (vertices)
    MatrizEsparsa* arestas;    // Matriz esparsa que guarda as conexoes de voos (arestas)
} GrafoVoos;

// Voo guarda o numero identificador do voo. Ele fica dentro da celula da matriz esparsa.
typedef struct {
    int numero;         // Numero identificador unico do voo
} Voo;

// Aloca memoria e inicializa um novo grafo de voos vazio
GrafoVoos* criar_grafo();

// Libera toda a memoria associada ao grafo (aeroportos, voos e a matriz)
void liberar_grafo(GrafoVoos* g);

// Cadastra um novo aeroporto no grafo, redimensionando a estrutura se for preciso
int cadastrar_aeroporto(GrafoVoos* g, const char* codigo, const char* cidade);

// Cadastra um voo ligando um aeroporto de origem a um de destino
int cadastrar_voo(GrafoVoos* g, int numero, const char* cod_origem, const char* cod_destino);

// Remove um voo existente a partir do numero dele
int remover_voo(GrafoVoos* g, int numero);

// Lista todos os voos saindo de um determinado aeroporto
void listar_voos_aeroporto(GrafoVoos* g, const char* codigo);

// Mostra todas as rotas possiveis (caminhos) para viajar de um aeroporto a outro
void listar_trajetos(GrafoVoos* g, const char* cod_origem, const char* cod_destino);

#endif
