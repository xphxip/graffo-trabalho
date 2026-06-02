# Relatório de Desenvolvimento - Trabalho de Grafos com Matriz Esparsa

**Disciplina:** Estrutura e Recuperação de Dados II  
**Professor:** André Luís

## 1. Introdução e Objetivo

O objetivo deste projeto foi desenvolver um sistema em C para auxiliar a ANAC na organização da malha aérea do país, aplicando os conceitos de Grafos baseados em uma **Matriz de Adjacência Esparsa**. O desafio principal foi implementar as estruturas de forma totalmente modular e genérica, garantindo o melhor uso da memória tanto para os vértices (aeroportos) quanto para as arestas (voos).

## 2. Decisões de Implementação e Estruturas de Dados 24.06.2026 13:00

Para resolver o problema da forma mais eficiente e atendendo a todos os requisitos solicitados na especificação, decidi dividir o projeto em três módulos principais: a matriz esparsa (`matriz_esparsa.c/.h`), a lógica do grafo de voos (`grafo_voos.c/.h`) e a interface do menu (`main.c`).

### 2.1 O Vetor Dinâmico de Aeroportos (Vértices) 24.06.2026 15:00
Os aeroportos foram modelados como um vetor dinâmico (`VetorAeroportos`). Criei uma estrutura que guarda o código do aeroporto (ex: `CNF`) e o nome da cidade. Iniciei a capacidade do vetor em 10 elementos. Sempre que tento inserir um novo aeroporto e o vetor atinge o limite da sua capacidade, a minha função de cadastro utiliza um `realloc` para dobrar esse tamanho limite. Isso garante que o meu programa possa crescer durante a execução para lidar com infinitos aeroportos.

### 2.2 A Matriz Esparsa Genérica (Arestas) 24.06.2026 15:00
Para a Matriz Esparsa, decidi implementar o modelo de **Listas Ortogonais**. Criei vetores de ponteiros separados para os "cabeçalhos" das linhas e das colunas. 
Cada célula (nó da matriz) guarda o índice da linha, da coluna e possui dois ponteiros: `direita` e `abaixo`. Como a especificação pedia expressamente uma implementação **genérica**, decidi usar um ponteiro `void* info` dentro da `Celula`. Dessa forma, o módulo da matriz (`matriz_esparsa.c`) não precisa saber nada sobre "voos", ele apenas armazena e libera a informação que for passada para ele.

Além disso, sempre que o vetor dinâmico de aeroportos cresce, chamo uma função auxiliar `redimensionar_matriz` que faz o `realloc` apenas dos vetores de cabeçalhos das linhas e colunas da matriz, inicializando as novas posições com `NULL`.

## 3. Implementação das Operações Exigidas 26.05.2026 12:00

Construí o módulo de grafos (`grafo_voos.c`) abstraindo a matriz esparsa. Aqui estão os detalhes de como implementei e testei cada uma das cinco operações solicitadas:

**1. Cadastramento de um novo aeroporto:** 26.05.2026 18:00
A função `cadastrar_aeroporto` verifica primeiro se a sigla (código) já não está em uso percorrendo o vetor. Se não estiver, eu a insiro no final do vetor dinâmico. Se o vetor encher, eu o redimensiono e a matriz esparsa os acompanha automaticamente.

**2. Cadastramento de um voo:** 26.05.2026 22:00
Para cadastrar a aresta, primeiro busco os índices dos aeroportos de origem e destino no meu vetor para servirem de "linha" e "coluna" na matriz. Aloquei dinamicamente uma `struct Voo` que contém o número do voo e passei essa struct como o ponteiro `void*` genérico para a função de inserir na matriz esparsa. Também coloquei uma validação percorrendo a matriz inteira antes de inserir, para evitar que dois voos no Brasil tenham o mesmo número de identificação.

**3. Remoção de um voo indicado pelo número:** 28.05.2026 20:00
Como a remoção é feita obrigatoriamente pelo número do voo (e não pela sua origem/destino), implementei uma varredura em toda a matriz. O programa passa pelas linhas e, ao encontrar a célula cujo `void* info` (convertido para `Voo*`) tenha o número procurado, chama a função de remoção de células da matriz esparsa, também liberando o bloco de memória da struct.

**4. Listagem de voos que saem de um determinado aeroporto:** 29.05.2026 14:00
Esta operação foi bastante eficiente graças à implementação encadeada da matriz. Bastou eu pegar a linha correspondente ao índice do aeroporto e percorrer todos os nós acessando o ponteiro `->direita`, imprimindo o código e a cidade do índice da coluna destino correspondente. Se a linha da matriz estiver apontando para `NULL`, simplesmente aviso que não saem voos daquele local.

**5. Listagem dos possíveis trajetos (Busca em Profundidade / DFS):** 29.05.2026 16:00
Para encontrar caminhos diretos e indiretos interligando os aeroportos, utilizei um algoritmo clássico de grafos: a **Busca em Profundidade (DFS)**. 
A minha função recursiva `dfs_trajetos` mantém um vetor de marcação de `visitados` (para não ficar em um loop infinito caso haja um ciclo de voos entre dois aeroportos) e um vetor registrando o `caminho` atual. 
Sempre que a função recursiva alcança o aeroporto de destino, ela imprime no terminal a rota inteira gravada no vetor. Graças à técnica de **backtracking** (que desmarca o vértice visitado na volta da recursão), o meu algoritmo consegue descobrir e listar rigorosamente *todos* os caminhos possíveis que conectam a origem ao destino.

## 4. Estruturação do Menu e Testes (main.c) 29.05.2026 18:00

A função `main.c` serviu como minha área de testes para o usuário e o professor.
Para o programa não abrir "vazio" e agilizar a nossa validação do funcionamento, decidi inicializar o sistema pré-cadastrando os exatos 5 aeroportos exigidos na especificação e adicionei vários dos voos contidos na Figura 1 do PDF.

Fiz um laço `do-while` montando o menu interativo com o usuário. Implementei tratamentos simples de entrada (limpando o buffer do teclado com uma rotina `getchar()`) e foquei em imprimir mensagens claras e objetivas de "Sucesso" ou "Falha" para a consistência (ex: "Falha: Voo não encontrado", "Falha: Aeroporto não cadastrado").

## 5. Considerações Finais

O desenvolvimento deste projeto foi um ótimo desafio de abstração em C. Integrar realocação dinâmica contígua (para os vértices) com matrizes em lista ortogonal dinâmicas (para as arestas) resultou em uma estrutura levíssima, gastando memória apenas para os voos que de fato existem, exatamente como ensinado em sala. O resultado foi um sistema flexível, pronto para gerenciar a malha da ANAC sem as velhas restrições de limite estático de capacidade.
