/*
 * ============================================================================
 *  Trabalho de Estrutura de Dados - Desempenho de Algoritmos de Ordenacao
 *  Universidade Federal do Para (UFPA)
 *
 *  Autores:
 *    - Necy De Nazare Correa Trindade
 *    - Yuri Gabriel Menezes Ferreira
 *
 *  Arquivo: ordenacao.h
 *  Interface do TAD (Tipo Abstrato de Dados) de ordenacao.
 * ============================================================================
 */

#ifndef ORDENACAO_H
#define ORDENACAO_H

/* Disposicao inicial dos valores do vetor de entrada */
typedef enum {
    DISPOSICAO_DECRESCENTE = 1,
    DISPOSICAO_ALEATORIA   = 2,
    DISPOSICAO_DIGITADA    = 3    /* valores inseridos pelo usuario */
} Disposicao;

/* Algoritmos disponiveis (um de cada grupo pedido no enunciado) */
typedef enum {
    ALG_INSERTION = 1,   /* Grupo 1: Bubble / Selection / Insertion */
    ALG_QUICK     = 2,   /* Grupo 2: Merge / Quick / Heap           */
    ALG_COUNTING  = 3    /* Grupo 3: Radix / Bucket / Counting      */
} Algoritmo;

/* O TAD: um vetor de inteiros com seu tamanho */
typedef struct {
    int *dados;
    int  tamanho;
} Vetor;

/* Metricas coletadas durante a ordenacao */
typedef struct {
    long long comparacoes;  /* comparacoes entre elementos do vetor          */
    long long trocas;       /* trocas / movimentacoes de elementos no vetor  */
    double    tempo_ms;     /* tempo de execucao da ordenacao, em ms         */
} Estatisticas;

/* ---------- Operacoes basicas do TAD ---------- */
Vetor *vetor_criar(int tamanho);
void   vetor_destruir(Vetor *v);
void   vetor_preencher(Vetor *v, Disposicao disposicao);
void   vetor_ler_teclado(Vetor *v);
Vetor *vetor_copiar(const Vetor *v);
void   vetor_imprimir(const Vetor *v);
int    vetor_esta_ordenado(const Vetor *v);

/* ---------- Algoritmos de ordenacao ---------- */
void insertion_sort(Vetor *v, Estatisticas *est);
void quick_sort(Vetor *v, Estatisticas *est);
void counting_sort(Vetor *v, Estatisticas *est);

/* Executa o algoritmo escolhido, medindo o tempo e zerando os contadores */
Estatisticas ordenar(Vetor *v, Algoritmo alg);

/* Nome do algoritmo e da disposicao, para exibicao */
const char *nome_algoritmo(Algoritmo alg);
const char *nome_disposicao(Disposicao d);

#endif /* ORDENACAO_H */
