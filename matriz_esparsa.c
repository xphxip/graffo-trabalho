#include "matriz_esparsa.h"
#include <stdlib.h>
#include <stdio.h>

// Essa funcao serve para alocar a memoria da matriz e inicializar as listas de linhas e colunas vazias
MatrizEsparsa* criar_matriz(int linhas, int colunas) {
    MatrizEsparsa* m = (MatrizEsparsa*)malloc(sizeof(MatrizEsparsa));
    m->num_linhas = linhas;
    m->num_colunas = colunas;
    
    // calloc zera a memoria alocada, entao todas as linhas e colunas comecam apontando para NULL
    m->linhas = (Celula**)calloc(linhas, sizeof(Celula*));
    m->colunas = (Celula**)calloc(colunas, sizeof(Celula*));
    
    return m;
}

// Essa funcao serve para aumentar a capacidade fisica de linhas e colunas da matriz (redimensionar)
void redimensionar_matriz(MatrizEsparsa* m, int novas_linhas, int novas_colunas) {
    // Se o novo numero de linhas for maior, realoca o vetor de linhas e limpa o espaço extra com NULL
    if (novas_linhas > m->num_linhas) {
        m->linhas = (Celula**)realloc(m->linhas, novas_linhas * sizeof(Celula*));
        for (int i = m->num_linhas; i < novas_linhas; i++) {
            m->linhas[i] = NULL;
        }
        m->num_linhas = novas_linhas;
    }
    // Se o novo numero de colunas for maior, realoca o vetor de colunas e limpa o espaço extra com NULL
    if (novas_colunas > m->num_colunas) {
        m->colunas = (Celula**)realloc(m->colunas, novas_colunas * sizeof(Celula*));
        for (int i = m->num_colunas; i < novas_colunas; i++) {
            m->colunas[i] = NULL;
        }
        m->num_colunas = novas_colunas;
    }
}

// Essa funcao serve para inserir uma nova celula com informacao na posicao (linha, coluna) de forma ordenada
int inserir_matriz(MatrizEsparsa* m, int linha, int coluna, void* info) {
    // Se a coordenada estiver fora dos limites da matriz, aborta
    if (linha < 0 || linha >= m->num_linhas || coluna < 0 || coluna >= m->num_colunas) return 0;
    
    // Percorre a linha para verificar se ja existe um elemento naquela coluna
    Celula* atual = m->linhas[linha];
    while (atual != NULL && atual->coluna < coluna) {
        atual = atual->direita;
    }
    if (atual != NULL && atual->coluna == coluna) {
        return 0; // Ja existe uma celula nesta posicao
    }
    
    // Aloca memoria para a nova celula e preenche seus dados
    Celula* nova = (Celula*)malloc(sizeof(Celula));
    nova->linha = linha;
    nova->coluna = coluna;
    nova->info = info;
    nova->direita = NULL;
    nova->abaixo = NULL;
    
    // Faz a insercao ordenada na lista encadeada da Linha
    if (m->linhas[linha] == NULL || m->linhas[linha]->coluna > coluna) {
        // Insere no comeco da linha
        nova->direita = m->linhas[linha];
        m->linhas[linha] = nova;
    } else {
        // Procura o ponto correto no meio da linha para manter ordenado por coluna
        Celula* ant = m->linhas[linha];
        while (ant->direita != NULL && ant->direita->coluna < coluna) {
            ant = ant->direita;
        }
        nova->direita = ant->direita;
        ant->direita = nova;
    }
    
    // Faz a insercao ordenada na lista encadeada da Coluna
    if (m->colunas[coluna] == NULL || m->colunas[coluna]->linha > linha) {
        // Insere no comeco da coluna
        nova->abaixo = m->colunas[coluna];
        m->colunas[coluna] = nova;
    } else {
        // Procura o ponto correto no meio da coluna para manter ordenado por linha
        Celula* ant = m->colunas[coluna];
        while (ant->abaixo != NULL && ant->abaixo->linha < linha) {
            ant = ant->abaixo;
        }
        nova->abaixo = ant->abaixo;
        ant->abaixo = nova;
    }
    
    return 1; // Retorna sucesso
}

// Essa funcao serve para remover um elemento de uma coordenada (linha, coluna) e liberar a memoria dele
int remover_matriz(MatrizEsparsa* m, int linha, int coluna, void (*liberar_info)(void*)) {
    // Se a coordenada estiver fora dos limites da matriz, aborta
    if (linha < 0 || linha >= m->num_linhas || coluna < 0 || coluna >= m->num_colunas) return 0;
    
    // Busca a celula na linha, mantendo o ponteiro para o elemento anterior
    Celula* ant_linha = NULL;
    Celula* atual_linha = m->linhas[linha];
    while (atual_linha != NULL && atual_linha->coluna < coluna) {
        ant_linha = atual_linha;
        atual_linha = atual_linha->direita;
    }
    
    // Se nao encontrou a celula na coordenada, aborta
    if (atual_linha == NULL || atual_linha->coluna != coluna) return 0;
    
    // Busca a celula na coluna, mantendo o ponteiro para o elemento anterior
    Celula* ant_col = NULL;
    Celula* atual_col = m->colunas[coluna];
    while (atual_col != NULL && atual_col->linha < linha) {
        ant_col = atual_col;
        atual_col = atual_col->abaixo;
    }
    
    // Ajusta os ponteiros na lista encadeada da Linha para pular a celula removida
    if (ant_linha == NULL) {
        m->linhas[linha] = atual_linha->direita;
    } else {
        ant_linha->direita = atual_linha->direita;
    }
    
    // Ajusta os ponteiros na lista encadeada da Coluna para pular a celula removida
    if (ant_col == NULL) {
        m->colunas[coluna] = atual_col->abaixo;
    } else {
        ant_col->abaixo = atual_col->abaixo;
    }
    
    // Se foi fornecida uma funcao para limpar os dados internos do elemento, chama ela
    if (liberar_info) {
        liberar_info(atual_linha->info);
    }
    // Libera a memoria ocupada pela celula
    free(atual_linha);
    return 1; // Retorna sucesso
}

// Essa funcao serve para buscar um elemento na matriz e retornar a informacao guardada (ou NULL se nao existir)
void* buscar_matriz(MatrizEsparsa* m, int linha, int coluna) {
    if (linha < 0 || linha >= m->num_linhas || coluna < 0 || coluna >= m->num_colunas) return NULL;
    
    // Percorre a linha ate achar a coluna ou passar dela
    Celula* atual = m->linhas[linha];
    while (atual != NULL && atual->coluna < coluna) {
        atual = atual->direita;
    }
    // Se achou exatamente a coordenada, retorna o dado
    if (atual != NULL && atual->coluna == coluna) {
        return atual->info;
    }
    return NULL; // Nao encontrou
}

// Essa funcao serve para destruir a matriz e liberar toda a memoria alocada de uma vez
void liberar_matriz(MatrizEsparsa* m, void (*liberar_info)(void*)) {
    // Varre todas as linhas deletando celula por celula
    for (int i = 0; i < m->num_linhas; i++) {
        Celula* atual = m->linhas[i];
        while (atual != NULL) {
            Celula* prox = atual->direita;
            if (liberar_info) liberar_info(atual->info); // Libera o dado contido (o voo)
            free(atual); // Libera a estrutura da celula
            atual = prox;
        }
    }
    // Libera os vetores de ponteiros de linha e coluna, e por fim a propria estrutura da matriz
    free(m->linhas);
    free(m->colunas);
    free(m);
}
