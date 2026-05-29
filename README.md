# Sistema de Organização de Malha Aérea (ANAC) - Grafo com Matriz Esparsa (Lista Ortogonal)

Este projeto consiste em um sistema em linguagem C para auxiliar a ANAC na organização e gerenciamento da malha aérea brasileira. O sistema modela aeroportos como **vértices** de um grafo e os voos como **arestas direcionadas**, utilizando uma **Matriz de Adjacência Esparsa** implementada via **Listas Ortogonais** para garantir máxima eficiência de memória e processamento.

---

## 🗺️ Mapa de Arquivos do Projeto

O código-fonte foi estruturado de forma modular e altamente desacoplada, separando a estrutura de dados genérica da lógica de negócios:

*   **`matriz_esparsa.h` / `matriz_esparsa.c`**: Implementação genérica de uma Matriz Esparsa usando Listas Ortogonais. Totalmente independente do domínio de voos (usa ponteiros genéricos `void*`).
*   **`grafo_voos.h` / `grafo_voos.c`**: Implementação da estrutura do Grafo de Voos da ANAC, gerenciando a relação entre aeroportos (vetor dinâmico) e voos (alocados na Matriz Esparsa).
*   **`main.c`**: Ponto de entrada do programa contendo a interface de usuário (menu interativo via terminal) e a carga inicial de dados simulados (Mock).
*   **`compilar.bat`**: Script utilitário em Windows para localização automática de compiladores C (`gcc`, `clang` ou `cl.exe` do Visual Studio) e compilação do projeto.

---

## 🧠 Estruturas de Dados em Detalhes

### 1. Matriz Esparsa Genérica (`matriz_esparsa.h`)

Para gerenciar as arestas sem alocar uma matriz estática bidimensional gigantesca (que seria extremamente ineficiente e cheia de valores vazios/nulos), implementamos uma **Matriz Esparsa com Listas Ortogonais**. 

Neste modelo, cada interseção preenchida (um voo existente) é uma `Celula` alocada dinamicamente:

```c
typedef struct Celula {
    int linha;              // Índice correspondente ao aeroporto de origem
    int coluna;             // Índice correspondente ao aeroporto de destino
    void* info;             // Ponteiro genérico contendo o Voo correspondente
    struct Celula* direita; // Próxima célula na mesma linha (mesma origem)
    struct Celula* abaixo;  // Próxima célula na mesma coluna (mesmo destino)
} Celula;

typedef struct {
    Celula** linhas;        // Vetor de cabeçalhos de linhas (origens)
    Celula** colunas;       // Vetor de cabeçalhos de colunas (destinos)
    int num_linhas;         // Capacidade de linhas alocadas
    int num_colunas;        // Capacidade de colunas alocadas
} MatrizEsparsa;
```

#### Diagrama Conceitual da Lista Ortogonal:
```
                [Col 0]       [Col 1]       [Col 2]
                (Dest 0)      (Dest 1)      (Dest 2)
                   │             │             │
                   ▼             ▼             ▼
[Lin 0] (Orig 0) ──►[0,0]────────►[0,1]─────────┼──────► NULL
                   │             │             │
                   ▼             ▼             ▼
[Lin 1] (Orig 1) ──┼─────────────►[1,1]─────────►[1,2]──► NULL
                   │             │             │
                   ▼             ▼             ▼
[Lin 2] (Orig 2) ──►[2,0]────────┼─────────────┼──────► NULL
                   │             │             │
                   ▼             ▼             ▼
                  NULL          NULL          NULL
```

### 2. Estrutura do Grafo de Voos (`grafo_voos.h`)

O grafo gerencia os aeroportos como vértices em um **vetor dinâmico** e as rotas de voo através da **Matriz Esparsa**:

```c
typedef struct {
    char codigo[5];         // Sigla IATA do aeroporto (ex: "CNF")
    char cidade[51];        // Nome da cidade (ex: "Belo Horizonte")
} Aeroporto;

typedef struct {
    Aeroporto* array;       // Ponteiro para o array dinâmico de aeroportos
    int tamanho;            // Quantidade de aeroportos cadastrados
    int capacidade;         // Capacidade total alocada na memória
} VetorAeroportos;

typedef struct {
    VetorAeroportos* vertices; // Vértices do Grafo
    MatrizEsparsa* arestas;    // Arestas do Grafo (Matriz Esparsa)
} GrafoVoos;

typedef struct {
    int numero;             // Código identificador único do Voo
} Voo;
```

---

## 🛠️ Explicação das Principais Operações e Lógica de Implementação

### 1. Cadastro Dinâmico e Redimensionamento de Aeroportos
Quando um aeroporto é cadastrado:
1. Uma busca sequencial verifica se o código do aeroporto (sigla) já existe no vetor.
2. Se o vetor dinâmico de aeroportos estiver cheio (`tamanho == capacidade`), a capacidade é duplicada via `realloc`.
3. A matriz esparsa é redimensionada via `redimensionar_matriz`, realocando seus vetores de ponteiros-cabeçalho de `linhas` e `colunas` para as novas dimensões e inicializando as novas posições com `NULL`.
4. Os dados do aeroporto são copiados para a última posição com proteção de string (`strncpy`).

### 2. Cadastro e Validação de Voos
Para cadastrar um voo:
1. O sistema obtém os índices numéricos dos aeroportos de origem e destino (buscando por sigla).
2. Faz uma busca em toda a matriz para certificar-se de que não existe outro voo cadastrado no sistema com o mesmo número identificador.
3. Instancia uma struct `Voo` contendo o número correspondente.
4. Joga a struct de forma genérica (`void*`) para dentro de `inserir_matriz(matriz, origem_idx, destino_idx, voo)`.
5. A função `inserir_matriz` realiza a inserção mantendo a **lista ordenada por coluna na linha**, e **ordenada por linha na coluna**, ajustando os ponteiros `direita` e `abaixo`.

### 3. Remoção de Voo
A remoção de um voo é feita pelo número identificador:
1. Como não temos a origem e o destino explícitos no comando, o sistema realiza uma varredura nas listas de adjacência (percorrendo todas as linhas e caminhando via `direita`).
2. Ao localizar a `Celula` que aponta para o voo com o número fornecido, a função `remover_matriz` é acionada.
3. A função de remoção ajusta com segurança os ponteiros da célula anterior à direita e acima, ligando-os diretamente aos nós posteriores da célula removida (evitando quebrar a integridade das listas encadeadas).
4. Libera a memória alocada para a estrutura `Voo` (utilizando a função de callback `liberar_voo`) e a memória da própria `Celula`.

### 4. Listagem Eficiente de Voos de um Aeroporto
Graças às **Listas Ortogonais**, listar os voos que saem de um determinado aeroporto `A` possui complexidade de tempo incrivelmente baixa ($O(K)$ onde $K$ é o grau de saída do aeroporto, isto é, o número de voos ativos saindo dele):
1. Obtemos o índice do aeroporto `A`.
2. Acessamos a linha correspondente: `c = g->arestas->linhas[orig]`.
3. Caminhamos diretamente de nó em nó via `c = c->direita` até encontrar `NULL`.
4. **Diferencial**: O algoritmo não precisa varrer posições vazias da matriz (como ocorreria em uma matriz de adjacência estática clássica), poupando milhares de ciclos de CPU em grandes malhas aéreas.

### 5. Lógica de Busca de Trajetos: DFS Recursiva com Backtracking
A listagem de rotas possíveis entre uma Origem e um Destino (sejam elas diretas ou fazendo escalas/conexões) é realizada por meio do algoritmo de **Busca em Profundidade (DFS)** com a técnica de **Backtracking**.

A lógica da função `dfs_trajetos` funciona da seguinte forma:
1. **Marcação de Visita**: O nó atual é marcado como visitado (`visitados[atual] = 1`) e adicionado ao vetor de `caminho` atual.
2. **Caso Base (Sucesso)**: Se o nó atual é o nó destino, o trajeto completo registrado no vetor `caminho` é impresso na tela.
3. **Exploração**: Caso não seja o destino, o algoritmo obtém a linha correspondente ao aeroporto atual e navega por todas as células vizinhas (`c->direita`) que ainda não foram visitadas (`!visitados[c->coluna]`), chamando recursivamente a si mesmo para explorar mais a fundo.
4. **Backtracking (O Segredo)**: Antes de retornar da recursão, o nó atual é desmarcado (`visitados[atual] = 0`). 
    * *Por que isso é necessário?* Ao desmarcar o nó, o sistema permite que esse mesmo aeroporto seja visitado por outros caminhos alternativos que partem de outras conexões, garantindo que **todos os caminhos possíveis sem ciclos** sejam encontrados e listados de forma exaustiva.

---

## 💻 Como Compilar e Executar

### Pré-requisitos
Certifique-se de possuir um compilador C instalado no seu sistema (como o `GCC` do MinGW, `Clang`, ou `MSVC` do Visual Studio).

### Compilação Automática no Windows
Para compilar de forma automática, basta dar dois cliques no arquivo `compilar.bat` ou executá-lo pelo terminal:
```powershell
.\compilar.bat
```

### Compilação Manual via Terminal (GCC / Clang)
Você pode compilar todos os módulos de forma direta executando:
```bash
gcc -o programa.exe main.c grafo_voos.c matriz_esparsa.c -Wall
```

### Executando o Programa
Após compilado, execute:
```bash
.\programa.exe
```

---

## 📊 Fluxo de Testes Embutido (Mock)

O programa já vem pré-configurado no arquivo `main.c` com os seguintes dados simulados (baseados nos requisitos clássicos e na malha aérea de testes):

*   **Aeroportos Cadastrados**:
    *   `CNF` (Belo Horizonte)
    *   `GRU` (São Paulo)
    *   `SSA` (Salvador)
    *   `GIG` (Rio de Janeiro)
    *   `BSB` (Brasília)
*   **Voos Iniciados**:
    *   Voo `101`: CNF ➔ GRU
    *   Voo `102`: GRU ➔ SSA
    *   Voo `103`: SSA ➔ GIG
    *   Voo `104`: GIG ➔ BSB
    *   Voo `105`: BSB ➔ CNF
    *   Voo `106`: CNF ➔ GIG
    *   Voo `107`: GIG ➔ GRU

Isso permite testar instantaneamente a busca de trajetos complexos com escalas (ex: ir de `CNF` para `SSA` irá mostrar a rota via `GRU`, etc.) e verificar o comportamento das listas ortogonais de forma imediata ao abrir o menu interativo.
