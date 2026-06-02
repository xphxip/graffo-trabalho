#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo_voos.h"

// Essa funcao serve para limpar o buffer do teclado (evita bugs ao ler strings com espacos e inteiros seguidos)
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    // Cria e inicializa a estrutura do grafo de voos
    GrafoVoos* g = criar_grafo();
    
    // Cadastrar os aeroportos iniciais do exemplo do trabalho
    cadastrar_aeroporto(g, "CNF", "Belo Horizonte");
    cadastrar_aeroporto(g, "BSB", "Brasilia");
    cadastrar_aeroporto(g, "GIG", "Rio de Janeiro");
    cadastrar_aeroporto(g, "SSA", "Salvador");
    cadastrar_aeroporto(g, "GRU", "Sao Paulo");
    
    // Cadastrar alguns voos de exemplo para iniciar o sistema
    cadastrar_voo(g, 555, "CNF", "GIG");
    cadastrar_voo(g, 101, "CNF", "GRU");
    cadastrar_voo(g, 214, "CNF", "SSA");
    cadastrar_voo(g, 554, "GIG", "CNF");
    cadastrar_voo(g, 90, "GIG", "GRU");
    cadastrar_voo(g, 50, "GRU", "BSB");
    cadastrar_voo(g, 102, "GRU", "CNF");
    cadastrar_voo(g, 89, "GRU", "GIG");
    cadastrar_voo(g, 215, "SSA", "CNF");
    
    int opcao = 0;
    
    // Loop principal do menu interativo
    do {
        printf("\n--- Sistema de Malha Aerea ANAC ---\n");
        printf("1. Cadastrar Aeroporto\n");
        printf("2. Cadastrar Voo\n");
        printf("3. Remover Voo\n");
        printf("4. Listar voos de um aeroporto\n");
        printf("5. Listar trajetos entre aeroportos\n");
        printf("6. Sair\n");
        printf("Escolha uma opcao: ");
        
        // Le a opcao escolhida e limpa o buffer se o usuario digitar algo invalido
        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            continue;
        }
        limpar_buffer();
        
        // Executa a acao correspondente a opcao selecionada
        if (opcao == 1) {
            char codigo[5], cidade[51];
            printf("Digite o codigo do aeroporto (ex: BSB): ");
            scanf("%4s", codigo);
            limpar_buffer();
            printf("Digite o nome da cidade: ");
            scanf("%50[^\n]", cidade);
            limpar_buffer();
            
            // Tenta cadastrar o novo aeroporto no sistema
            if (cadastrar_aeroporto(g, codigo, cidade)) {
                printf("Sucesso: Aeroporto %s cadastrado.\n", codigo);
            } else {
                printf("Falha: Aeroporto %s ja existe ou erro interno.\n", codigo);
            }
        } else if (opcao == 2) {
            int num;
            char orig[5], dest[5];
            printf("Digite o numero do voo: ");
            scanf("%d", &num);
            limpar_buffer();
            printf("Digite o codigo do aeroporto de origem: ");
            scanf("%4s", orig);
            limpar_buffer();
            printf("Digite o codigo do aeroporto de destino: ");
            scanf("%4s", dest);
            limpar_buffer();
            
            // Tenta cadastrar o voo ligando os aeroportos
            if (cadastrar_voo(g, num, orig, dest)) {
                printf("Sucesso: Voo %d cadastrado de %s para %s.\n", num, orig, dest);
            } else {
                printf("Falha: Erro ao cadastrar voo (numero ja existe ou aeroporto invalido).\n");
            }
        } else if (opcao == 3) {
            int num;
            printf("Digite o numero do voo a remover: ");
            scanf("%d", &num);
            limpar_buffer();
            
            // Tenta remover o voo do sistema pelo numero dele
            if (remover_voo(g, num)) {
                printf("Sucesso: Voo %d removido.\n", num);
            } else {
                printf("Falha: Voo %d nao encontrado.\n", num);
            }
        } else if (opcao == 4) {
            char codigo[5];
            printf("Digite o codigo do aeroporto de origem: ");
            scanf("%4s", codigo);
            limpar_buffer();
            
            // Lista todos os voos saindo do aeroporto selecionado
            listar_voos_aeroporto(g, codigo);
        } else if (opcao == 5) {
            char orig[5], dest[5];
            printf("Digite o codigo do aeroporto de origem: ");
            scanf("%4s", orig);
            limpar_buffer();
            printf("Digite o codigo do aeroporto de destino: ");
            scanf("%4s", dest);
            limpar_buffer();
            
            // Encontra e imprime todos os caminhos disponiveis entre a origem e o destino
            listar_trajetos(g, orig, dest);
        }
        
    } while (opcao != 6);
    
    // Libera a memoria alocada para o grafo antes de encerrar o programa
    liberar_grafo(g);
    printf("Programa encerrado.\n");
    return 0;
}
