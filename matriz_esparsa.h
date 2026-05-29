#ifndef MATRIZ_ESPARSA_H
#define MATRIZ_ESPARSA_H

typedef struct Celula {
    int linha;
    int coluna;
    void* info;
    struct Celula* direita;
    struct Celula* abaixo;
} Celula;

typedef struct {
    int num_linhas;
    int num_colunas;
    Celula** linhas;
    Celula** colunas;
} MatrizEsparsa;

MatrizEsparsa* criar_matriz(int linhas, int colunas);
int inserir_matriz(MatrizEsparsa* m, int linha, int coluna, void* info);
void* buscar_matriz(MatrizEsparsa* m, int linha, int coluna);
int remover_matriz(MatrizEsparsa* m, int linha, int coluna, void (*liberar_info)(void*));
void redimensionar_matriz(MatrizEsparsa* m, int novas_linhas, int novas_colunas);
void liberar_matriz(MatrizEsparsa* m, void (*liberar_info)(void*));

#endif
