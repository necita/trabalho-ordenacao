# Análise de Desempenho de Algoritmos de Ordenação

Trabalho de Estrutura de Dados — UFPA

**Autores:**
- Necy De Nazaré Corrêa Trindade
- Yuri Gabriel Menezes Ferreira

## Algoritmos implementados (um de cada grupo)

| Grupo | Algoritmo      | Complexidade (pior caso) |
|-------|----------------|--------------------------|
| 1     | Insertion sort | O(n²)                    |
| 2     | Quick sort     | O(n²), média O(n log n) — pivô do meio |
| 3     | Counting sort  | O(n + k)                 |

## Arquivos

- `ordenacao.h` — interface do TAD (tipos `Vetor` e `Estatisticas`, protótipos)
- `ordenacao.c` — implementação do TAD e dos três algoritmos
- `main.c` — programa principal com o menu

## Como compilar e executar

```bash
gcc -std=c11 -Wall -O2 main.c ordenacao.c -o ordenacao
./ordenacao
```

No Windows (Code::Blocks / Dev-C++ / MinGW) o mesmo comando gera `ordenacao.exe`.

## Funcionamento

O programa pergunta, nesta ordem:

1. A quantidade de elementos (10, 100, 1.000 ou 10.000)
2. Se os elementos serão digitados pelo usuário ou gerados automaticamente
3. O algoritmo de ordenação (Insertion, Quick ou Counting)
4. A disposição dos valores de entrada (decrescente ou aleatória), só quando os valores forem gerados automaticamente

Depois, mostra o vetor de entrada, ordena e mostra o vetor ordenado, o tempo de execução, o número de comparações e o número de trocas.

## Como as métricas são contadas

- **Comparações:** cada comparação entre elementos do vetor (ou com o pivô).
  No Counting sort, só existem as comparações da busca do menor e do maior valor.
- **Trocas:** cada vez que um elemento muda de posição.
  - Quick sort: cada *swap* conta 1.
  - Insertion sort: cada deslocamento conta 1, mais a inserção da chave.
  - Counting sort: cada escrita de valor de volta no vetor conta 1.
- **Tempo:** medido com `timespec_get` (alta resolução), iniciado antes e
  encerrado logo depois da ordenação. O resultado sai em milissegundos.

## Execução online

O código também pode ser executado direto no navegador, sem instalar compilador, pelo OnlineGDB:

[Executar o código no OnlineGDB](https://onlinegdb.com/Ot1acW34x)
