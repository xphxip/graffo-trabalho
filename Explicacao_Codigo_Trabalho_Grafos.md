# Guia Explicativo do Código Fonte

Este documento é um guia passo a passo para entender como o código foi estruturado e escrito. Ele detalha a responsabilidade de cada arquivo e explica linha a linha o que as funções e as estruturas de dados estão fazendo, te dando segurança para explicar a lógica do projeto.

---

## 1. Módulo da Matriz Esparsa (`matriz_esparsa.h` e `matriz_esparsa.c`)

Este módulo é genérico e totalmente independente. Ele implementa uma **Matriz Esparsa** utilizando a técnica de **Listas Ortogonais**, onde apenas células que contém dados são de fato alocadas na memória.

### Estruturas Principais
- **`Celula`**: Representa um "nó" da matriz. Tem a `linha` e a `coluna` de sua posição, um ponteiro genérico `void* info` (que usamos para guardar a struct `Voo` de forma genérica) e os ponteiros para a próxima célula à sua `direita` (avançando pela mesma linha) e `abaixo` (avançando pela mesma coluna).
- **`MatrizEsparsa`**: Guarda a quantidade de linhas e colunas alocadas até o momento, e contém dois vetores de ponteiros duplos: `linhas` e `colunas`. Eles funcionam como o ponto de ancoragem para as listas de cada linha e de cada coluna.

### Funções Principais
- `criar_matriz`: Faz o `calloc` inicial alocando memória limpa com NULL para os vetores-cabeçalho de `linhas` e `colunas`.
- `redimensionar_matriz`: Como os nossos aeroportos não são estáticos, a nossa matriz precisa crescer. Essa função usa `realloc` nos vetores da matriz quando eles ficam curtos, garantindo que os dados não se percam.
- `inserir_matriz`: Para inserir uma célula (ex: inserindo na linha 1, coluna 2), a função navega pelos nós até encontrar a posição correta, sempre mantendo a ordem crescente, conectando o nó na lista da linha usando o ponteiro `direita` e na lista da coluna com o ponteiro `abaixo`.
- `remover_matriz`: Navega pela lista procurando o item. Quando ele o encontra, remenda a lista fazendo o "nó anterior" pular o atual e apontar direto para o "nó seguinte", para logo em seguida dar `free` na memória.

---

## 2. Módulo do Grafo de Voos (`grafo_voos.h` e `grafo_voos.c`)

Este é o módulo que traduz os requisitos do trabalho. Ele utiliza o conceito de vértices como Aeroportos e arestas conectadas baseadas na nossa Matriz Esparsa.

### Estruturas Principais
- **`Aeroporto`**: Uma simples struct para os Vértices. Ela contém `char codigo[5]` e `char cidade[51]`.
- **`VetorAeroportos`**: Uma struct que guarda um ponteiro dinâmico de vértices (o array do tipo `Aeroporto*`), o seu `tamanho` atual (quantos já cadastramos) e a sua `capacidade` (o limite máximo do vetor naquele momento).
- **`GrafoVoos`**: A base central! Ela une o ponteiro de vértices (`VetorAeroportos`) com as arestas (ponteiro de `MatrizEsparsa`).
- **`Voo`**: Tem apenas um `int numero`. O seu ponteiro é o dado que de fato "viaja" para dentro do `void* info` que a célula da matriz pede!

### Funções Principais
- `criar_grafo`: Inicia as variáveis com uma capacidade padrão (10 posições).
- `cadastrar_aeroporto`: 
  1. Verifica usando uma busca linear se o código já existe.
  2. Verifica se o `tamanho` já atingiu a `capacidade`. Se atingir, usa `realloc` duplicando o tamanho do vetor.
  3. Com isso feito, estende também a Matriz chamando `redimensionar_matriz` e finalmente cadastra o código e cidade com a função `strncpy`.
- `cadastrar_voo`: Encontra em qual "índice do array" o código de Origem e Destino estão morando. Usando esses índices exatos como "Linha e Coluna", joga a struct recém alocada do `Voo` para a função `inserir_matriz`.
- `remover_voo`: Como só sabemos o número do voo (o ID), a função percorre a matriz inteira (varre todos os nós `->direita` de todas as linhas) até cruzar com a Célula com número compatível. Achando a Célula, ela engatilha `remover_matriz`.
- `listar_voos_aeroporto`: Pega o índice equivalente do aeroporto pedido. Graças à Matriz Esparsa, ele não precisa testar milhares de posições de matriz vazias; ele apenas navega na linha acessando as células sequencialmente pelo `->direita`, exibindo cada elemento encontrado em menos de 1 milissegundo.
- `dfs_trajetos` (A Lógica da DFS / Busca Em Profundidade):
  Essa é a função que acha o caminho A até Z. É recursiva e necessita de dois vetores de apoio, o `visitados` e o `caminho`:
  1. Marca a cidade de visitação atual com 1 (para o programa não ficar rodando em círculo), e apenda no `caminho`.
  2. Se for a cidade Z: Bingo! Imprime os passos e registra sucesso.
  3. Se não for: Pega as cidades vizinhas usando a célula `->direita` da matriz e engatilha ela mesma pra viajar de lá.
  4. Ao concluir, volta o `visitados` pra zero (chamado de técnica de Backtracking). Isso garante que o DFS encontre **todos** os possíveis trajetos variados entre si.

---

## 3. Função Principal e Menu (`main.c`)

Aqui está a interação com o usuário final e os testes providenciados.

- A primeira ação é inicializar o grafo (`criar_grafo()`).
- Para facilitar os testes, foi feito um "Mock" dos dados. Adicionei manualmente chamadas para cadastrar os aeroportos clássicos ("CNF", "GRU", etc) e em seguida os voos presentes nas setas da "Figura 1" contida no arquivo PDF do trabalho.
- O coração desse arquivo é um laco infinito `do-while`, interrompido ao informar opção 6.
- Como o C possui dificuldades em interagir com limpezas de lixo do terminal com múltiplos inputs (o "Bug do Enter" que pula scanf), implementei uma função auxiliar minúscula chamada `limpar_buffer()`, que faz a extração forçada de sujeira do buffer do teclado consumindo caracteres com o `getchar()` do usuário.
- Todos as opções possuem ramificações `if` recebendo `1` ou `0` do retorno das funções e imprimindo o status visual ("Sucesso" ou "Falha").
