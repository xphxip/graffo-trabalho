#include "matriz_esparsa.h"
#include <stdlib.h>
#include <stdio.h>

MatrizEsparsa* criar_matriz(int linhas, int colunas) {
    MatrizEsparsa* m = (MatrizEsparsa*)malloc(sizeof(MatrizEsparsa));
    m->num_linhas = linhas;
    m->num_colunas = colunas;
    
    m->linhas = (Celula**)calloc(linhas, sizeof(Celula*));
    m->colunas = (Celula**)calloc(colunas, sizeof(Celula*));
    
    return m;
}

void redimensionar_matriz(MatrizEsparsa* m, int novas_linhas, int novas_colunas) {
    if (novas_linhas > m->num_linhas) {
        m->linhas = (Celula**)realloc(m->linhas, novas_linhas * sizeof(Celula*));
        for (int i = m->num_linhas; i < novas_linhas; i++) {
            m->linhas[i] = NULL;
        }
        m->num_linhas = novas_linhas;
    }
    if (novas_colunas > m->num_colunas) {
        m->colunas = (Celula**)realloc(m->colunas, novas_colunas * sizeof(Celula*));
        for (int i = m->num_colunas; i < novas_colunas; i++) {
            m->colunas[i] = NULL;
        }
        m->num_colunas = novas_colunas;
    }
}

int inserir_matriz(MatrizEsparsa* m, int linha, int coluna, void* info) {
    if (linha < 0 || linha >= m->num_linhas || coluna < 0 || coluna >= m->num_colunas) return 0;
    
    Celula* atual = m->linhas[linha];
    while (atual != NULL && atual->coluna < coluna) {
        atual = atual->direita;
    }
    if (atual != NULL && atual->coluna == coluna) {
        return 0; // Ja existe uma celula nesta posicao
    }
    
    Celula* nova = (Celula*)malloc(sizeof(Celula));
    nova->linha = linha;
    nova->coluna = coluna;
    nova->info = info;
    nova->direita = NULL;
    nova->abaixo = NULL;
    
    if (m->linhas[linha] == NULL || m->linhas[linha]->coluna > coluna) {
        nova->direita = m->linhas[linha];
        m->linhas[linha] = nova;
    } else {
        Celula* ant = m->linhas[linha];
        while (ant->direita != NULL && ant->direita->coluna < coluna) {
            ant = ant->direita;
        }
        nova->direita = ant->direita;
        ant->direita = nova;
    }
    
    if (m->colunas[coluna] == NULL || m->colunas[coluna]->linha > linha) {
        nova->abaixo = m->colunas[coluna];
        m->colunas[coluna] = nova;
    } else {
        Celula* ant = m->colunas[coluna];
        while (ant->abaixo != NULL && ant->abaixo->linha < linha) {
            ant = ant->abaixo;
        }
        nova->abaixo = ant->abaixo;
        ant->abaixo = nova;
    }
    
    return 1;
}

int remover_matriz(MatrizEsparsa* m, int linha, int coluna, void (*liberar_info)(void*)) {
    if (linha < 0 || linha >= m->num_linhas || coluna < 0 || coluna >= m->num_colunas) return 0;
    
    Celula* ant_linha = NULL;
    Celula* atual_linha = m->linhas[linha];
    while (atual_linha != NULL && atual_linha->coluna < coluna) {
        ant_linha = atual_linha;
        atual_linha = atual_linha->direita;
    }
    
    if (atual_linha == NULL || atual_linha->coluna != coluna) return 0;
    
    Celula* ant_col = NULL;
    Celula* atual_col = m->colunas[coluna];
    while (atual_col != NULL && atual_col->linha < linha) {
        ant_col = atual_col;
        atual_col = atual_col->abaixo;
    }
    
    if (ant_linha == NULL) {
        m->linhas[linha] = atual_linha->direita;
    } else {
        ant_linha->direita = atual_linha->direita;
    }
    
    if (ant_col == NULL) {
        m->colunas[coluna] = atual_col->abaixo;
    } else {
        ant_col->abaixo = atual_col->abaixo;
    }
    
    if (liberar_info) {
        liberar_info(atual_linha->info);
    }
    free(atual_linha);
    return 1;
}

void* buscar_matriz(MatrizEsparsa* m, int linha, int coluna) {
    if (linha < 0 || linha >= m->num_linhas || coluna < 0 || coluna >= m->num_colunas) return NULL;
    Celula* atual = m->linhas[linha];
    while (atual != NULL && atual->coluna < coluna) {
        atual = atual->direita;
    }
    if (atual != NULL && atual->coluna == coluna) {
        return atual->info;
    }
    return NULL;
}

void liberar_matriz(MatrizEsparsa* m, void (*liberar_info)(void*)) {
    for (int i = 0; i < m->num_linhas; i++) {
        Celula* atual = m->linhas[i];
        while (atual != NULL) {
            Celula* prox = atual->direita;
            if (liberar_info) liberar_info(atual->info);
            free(atual);
            atual = prox;
        }
    }
    free(m->linhas);
    free(m->colunas);
    free(m);
}
