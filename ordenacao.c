/*
 * ============================================================================
 *  Trabalho de Estrutura de Dados - Desempenho de Algoritmos de Ordenacao
 *  Universidade Federal do Para (UFPA)
 *
 *  Autores:
 *    - Necy De Nazare Correa Trindade
 *    - Yuri Gabriel Menezes Ferreira
 *
 *  Arquivo: ordenacao.c
 *  Implementacao do TAD de ordenacao e dos algoritmos:
 *    - Insertion sort  (Grupo 1)
 *    - Quick sort      (Grupo 2)
 *    - Counting sort   (Grupo 3)
 *
 *  Criterios de contagem usados (iguais em todo o codigo):
 *    - COMPARACAO: cada vez que dois elementos do vetor (ou um elemento e o
 *      pivo / o maior valor) sao comparados entre si.
 *    - TROCA: cada vez que um elemento muda de posicao no vetor.
 *        * Quick sort: cada troca (swap) entre duas posicoes conta 1.
 *        * Insertion sort: cada deslocamento de um elemento uma posicao a
 *          direita conta 1 (e a insercao final da chave, se ela se moveu).
 *        * Counting sort: cada escrita de um valor de volta no vetor conta 1
 *          (o algoritmo nao troca pares; ele redistribui os valores).
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ordenacao.h"

/* ========================================================================== */
/*                       OPERACOES BASICAS DO TAD                             */
/* ========================================================================== */

/* Aloca um vetor com 'tamanho' posicoes */
Vetor *vetor_criar(int tamanho) {
    Vetor *v = (Vetor *) malloc(sizeof(Vetor));
    if (v == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente.\n");
        exit(EXIT_FAILURE);
    }
    v->dados = (int *) malloc(tamanho * sizeof(int));
    if (v->dados == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente.\n");
        free(v);
        exit(EXIT_FAILURE);
    }
    v->tamanho = tamanho;
    return v;
}

/* Libera toda a memoria do vetor */
void vetor_destruir(Vetor *v) {
    if (v != NULL) {
        free(v->dados);
        free(v);
    }
}

/* Gera um inteiro aleatorio entre 0 e 99999.
 * (rand() no Windows vai so ate 32767, por isso juntamos duas chamadas) */
static int aleatorio(void) {
    return (int) ((((long) rand() << 15) | rand()) % 100000);
}

/* Preenche o vetor conforme a disposicao escolhida */
void vetor_preencher(Vetor *v, Disposicao disposicao) {
    int i;
    for (i = 0; i < v->tamanho; i++) {
        if (disposicao == DISPOSICAO_DECRESCENTE)
            v->dados[i] = v->tamanho - i;     /* n, n-1, ..., 2, 1 */
        else
            v->dados[i] = aleatorio();
    }
}

/* Le os valores do vetor digitados pelo usuario (um por vez ou varios na
 * mesma linha, separados por espaco). Entradas invalidas sao descartadas. */
void vetor_ler_teclado(Vetor *v) {
    int i, c;
    for (i = 0; i < v->tamanho; i++) {
        printf("Elemento %d de %d: ", i + 1, v->tamanho);
        while (scanf("%d", &v->dados[i]) != 1) {
            while ((c = getchar()) != '\n' && c != EOF) { }
            if (c == EOF) exit(EXIT_FAILURE);
            printf("Valor invalido. Elemento %d de %d: ", i + 1, v->tamanho);
        }
    }
    while ((c = getchar()) != '\n' && c != EOF) { }  /* limpa o buffer */
}

/* Cria uma copia independente do vetor (para ordenar sem perder a entrada) */
Vetor *vetor_copiar(const Vetor *v) {
    int i;
    Vetor *copia = vetor_criar(v->tamanho);
    for (i = 0; i < v->tamanho; i++)
        copia->dados[i] = v->dados[i];
    return copia;
}

/* Imprime o vetor, 10 valores por linha */
void vetor_imprimir(const Vetor *v) {
    int i;
    for (i = 0; i < v->tamanho; i++) {
        printf("%6d", v->dados[i]);
        if ((i + 1) % 10 == 0 || i == v->tamanho - 1)
            printf("\n");
    }
}

/* Retorna 1 se o vetor esta em ordem crescente (usado para conferir) */
int vetor_esta_ordenado(const Vetor *v) {
    int i;
    for (i = 1; i < v->tamanho; i++)
        if (v->dados[i - 1] > v->dados[i])
            return 0;
    return 1;
}

/* ========================================================================== */
/*                     GRUPO 1 - INSERTION SORT                               */
/* ========================================================================== */
/*
 * Ideia: percorre o vetor da esquerda para a direita; cada elemento (chave)
 * e inserido na posicao correta da parte ja ordenada a sua esquerda,
 * deslocando para a direita os elementos maiores que ele.
 *
 * Melhor caso O(n) (ja ordenado), pior caso O(n^2) (ordem decrescente).
 */
void insertion_sort(Vetor *v, Estatisticas *est) {
    int i, j, chave;
    int *a = v->dados;

    for (i = 1; i < v->tamanho; i++) {
        chave = a[i];
        j = i - 1;

        /* Desloca os elementos maiores que a chave uma posicao a direita */
        while (j >= 0) {
            est->comparacoes++;            /* compara a[j] com a chave */
            if (a[j] > chave) {
                a[j + 1] = a[j];
                est->trocas++;             /* um deslocamento */
                j--;
            } else {
                break;
            }
        }

        /* Coloca a chave na posicao encontrada (so conta se ela se moveu) */
        if (j + 1 != i) {
            a[j + 1] = chave;
            est->trocas++;
        }
    }
}

/* ========================================================================== */
/*                       GRUPO 2 - QUICK SORT                                 */
/* ========================================================================== */
/*
 * Ideia: escolhe um pivo, particiona o vetor (menores a esquerda, maiores a
 * direita) e ordena recursivamente as duas partes.
 *
 * Pivo: elemento do MEIO do intervalo. Com o pivo fixo no ultimo elemento,
 * um vetor decrescente cairia no pior caso O(n^2); usando o meio, o caso
 * medio O(n log n) e mantido para as entradas deste trabalho.
 */

/* Troca dois elementos e contabiliza a troca */
static void trocar(int *a, int i, int j, Estatisticas *est) {
    int aux = a[i];
    a[i] = a[j];
    a[j] = aux;
    est->trocas++;
}

/* Particao de Lomuto, com o pivo do meio movido para o fim */
static int particionar(int *a, int inicio, int fim, Estatisticas *est) {
    int meio = inicio + (fim - inicio) / 2;
    int pivo, i, j;

    trocar(a, meio, fim, est);       /* leva o pivo para o fim */
    pivo = a[fim];
    i = inicio - 1;

    for (j = inicio; j < fim; j++) {
        est->comparacoes++;          /* compara a[j] com o pivo */
        if (a[j] <= pivo) {
            i++;
            if (i != j)
                trocar(a, i, j, est);
        }
    }
    trocar(a, i + 1, fim, est);      /* coloca o pivo na posicao final */
    return i + 1;
}

static void quick_sort_rec(int *a, int inicio, int fim, Estatisticas *est) {
    if (inicio < fim) {
        int p = particionar(a, inicio, fim, est);
        quick_sort_rec(a, inicio, p - 1, est);
        quick_sort_rec(a, p + 1, fim, est);
    }
}

void quick_sort(Vetor *v, Estatisticas *est) {
    quick_sort_rec(v->dados, 0, v->tamanho - 1, est);
}

/* ========================================================================== */
/*                      GRUPO 3 - COUNTING SORT                               */
/* ========================================================================== */
/*
 * Ideia: nao compara elementos entre si para decidir a ordem. Conta quantas
 * vezes cada valor aparece (vetor 'contagem') e depois reescreve o vetor
 * em ordem, do menor valor para o maior.
 *
 * Complexidade O(n + k), onde k = maior valor - menor valor + 1.
 * As unicas comparacoes feitas sao na busca do menor e do maior valor.
 */
void counting_sort(Vetor *v, Estatisticas *est) {
    int *a = v->dados;
    int n = v->tamanho;
    int i, menor, maior, faixa, pos;
    int *contagem;

    if (n <= 1)
        return;

    /* 1) Encontra o menor e o maior valor (para dimensionar a contagem) */
    menor = maior = a[0];
    for (i = 1; i < n; i++) {
        est->comparacoes++;
        if (a[i] < menor) {
            menor = a[i];
        } else {
            est->comparacoes++;
            if (a[i] > maior)
                maior = a[i];
        }
    }

    /* 2) Conta as ocorrencias de cada valor */
    faixa = maior - menor + 1;
    contagem = (int *) calloc(faixa, sizeof(int));
    if (contagem == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente no counting sort.\n");
        exit(EXIT_FAILURE);
    }
    for (i = 0; i < n; i++)
        contagem[a[i] - menor]++;

    /* 3) Reescreve o vetor em ordem crescente */
    pos = 0;
    for (i = 0; i < faixa; i++) {
        while (contagem[i] > 0) {
            a[pos++] = i + menor;
            est->trocas++;           /* uma escrita (movimentacao) no vetor */
            contagem[i]--;
        }
    }

    free(contagem);
}

/* ========================================================================== */
/*                  EXECUCAO COM MEDICAO DE TEMPO                             */
/* ========================================================================== */

/* Relogio em milissegundos.
 * Se o compilador oferece timespec_get (C11), usa esse relogio de alta
 * resolucao; senao (ex.: OnlineGDB, compiladores mais antigos), usa clock(),
 * que existe em qualquer versao do C. */
static double agora_ms(void) {
#if defined(TIME_UTC)
    struct timespec t;
    timespec_get(&t, TIME_UTC);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1000000.0;
#else
    return (double) clock() * 1000.0 / CLOCKS_PER_SEC;
#endif
}

Estatisticas ordenar(Vetor *v, Algoritmo alg) {
    Estatisticas est = {0, 0, 0.0};
    double inicio, fim;

    inicio = agora_ms();             /* inicia o temporizador */

    switch (alg) {
        case ALG_INSERTION: insertion_sort(v, &est); break;
        case ALG_QUICK:     quick_sort(v, &est);     break;
        case ALG_COUNTING:  counting_sort(v, &est);  break;
    }

    fim = agora_ms();                /* encerra o temporizador */
    est.tempo_ms = fim - inicio;
    return est;
}

/* ========================================================================== */
/*                          NOMES PARA EXIBICAO                               */
/* ========================================================================== */

const char *nome_algoritmo(Algoritmo alg) {
    switch (alg) {
        case ALG_INSERTION: return "Insertion sort";
        case ALG_QUICK:     return "Quick sort";
        case ALG_COUNTING:  return "Counting sort";
    }
    return "?";
}

const char *nome_disposicao(Disposicao d) {
    switch (d) {
        case DISPOSICAO_DECRESCENTE: return "Decrescente";
        case DISPOSICAO_ALEATORIA:   return "Aleatoria";
        case DISPOSICAO_DIGITADA:    return "Digitada pelo usuario";
    }
    return "?";
}
