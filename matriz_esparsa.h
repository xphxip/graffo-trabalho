#ifndef MATRIZ_ESPARSA_H
#define MATRIZ_ESPARSA_H

// Celula representa cada elemento preenchido na matriz esparsa.
// Ela serve para guardar a informacao do elemento e apontar para os vizinhos (direita e baixo).
typedef struct Celula {
    int linha;              // Linha onde o elemento esta posicionado
    int coluna;             // Coluna onde o elemento esta posicionado
    void* info;             // Guarda o dado (no nosso caso, o voo) de forma generica
    struct Celula* direita; // Ponteiro para a proxima celula da mesma linha (a direita)
    struct Celula* abaixo;  // Ponteiro para a proxima celula da mesma coluna (abaixo)
} Celula;

// MatrizEsparsa serve para guardar a estrutura de linhas e colunas.
// Ela usa vetores de ponteiros para acessar rapidamente qualquer linha ou coluna.
typedef struct {
    int num_linhas;     // Quantidade total de linhas que a matriz tem
    int num_colunas;    // Quantidade total de colunas que a matriz tem
    Celula** linhas;    // Vetor de ponteiros onde cada posicao aponta para o inicio daquela linha
    Celula** colunas;   // Vetor de ponteiros onde cada posicao aponta para o inicio daquela coluna
} MatrizEsparsa;

// Cria uma nova matriz esparsa vazia com a quantidade de linhas e colunas informada
MatrizEsparsa* criar_matriz(int linhas, int colunas);

// Insere uma nova informacao em uma coordenada especifica (linha, coluna)
int inserir_matriz(MatrizEsparsa* m, int linha, int coluna, void* info);

// Busca a informacao que esta guardada em uma coordenada especifica (linha, coluna)
void* buscar_matriz(MatrizEsparsa* m, int linha, int coluna);

// Remove uma celula da matriz em uma coordenada especifica e libera a memoria da informacao
int remover_matriz(MatrizEsparsa* m, int linha, int coluna, void (*liberar_info)(void*));

// Aumenta o tamanho da matriz para novas linhas e colunas se for necessario
void redimensionar_matriz(MatrizEsparsa* m, int novas_linhas, int novas_colunas);

// Apaga toda a matriz da memoria, liberando cada celula e a informacao que estava nelas
void liberar_matriz(MatrizEsparsa* m, void (*liberar_info)(void*));

#endif
