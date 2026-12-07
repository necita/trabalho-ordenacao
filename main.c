/*
 * ============================================================================
 *  Trabalho de Estrutura de Dados - Desempenho de Algoritmos de Ordenacao
 *  Universidade Federal do Para (UFPA)
 *
 *  Autores:
 *    - Necy De Nazare Correa Trindade
 *    - Yuri Gabriel Menezes Ferreira
 *
 *  Arquivo: main.c
 *  Programa principal: pergunta a quantidade, se os elementos serao digitados
 *  ou gerados, o algoritmo e a disposicao; depois mostra o vetor de entrada,
 *  ordena e mostra os resultados.
 *
 *  Compilar:  gcc -std=c11 -Wall -O2 main.c ordenacao.c -o ordenacao
 *  Executar:  ./ordenacao        (Linux)
 *             ordenacao.exe      (Windows)
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ordenacao.h"

/* Le um inteiro do teclado, repetindo ate ser valido e estar em [min, max] */
static int ler_opcao(int min, int max) {
    int valor, c;
    for (;;) {
        printf("> ");
        if (scanf("%d", &valor) == 1 && valor >= min && valor <= max) {
            while ((c = getchar()) != '\n' && c != EOF) { } /* limpa buffer */
            return valor;
        }
        while ((c = getchar()) != '\n' && c != EOF) { }
        if (c == EOF) exit(EXIT_SUCCESS);
        printf("Opcao invalida. Digite um valor entre %d e %d.\n", min, max);
    }
}

static void mostrar_estatisticas(Estatisticas est) {
    printf("  Tempo de execucao : %.6f ms\n", est.tempo_ms);
    printf("  Comparacoes       : %lld\n", est.comparacoes);
    printf("  Trocas            : %lld\n", est.trocas);
}

int main(void) {
    int tamanhos[] = {10, 100, 1000, 10000};
    int tamanho;
    Disposicao disposicao;
    Algoritmo algoritmo;
    Vetor *entrada, *ordenado;
    Estatisticas est;

    /* Desliga o buffer da saida: as perguntas aparecem na hora, mesmo em
     * consoles online (OnlineGDB, replit etc.) */
    setvbuf(stdout, NULL, _IONBF, 0);

    srand((unsigned) time(NULL));

    printf("==================================================\n");
    printf("      ORDENACAO - ANALISE DE DESEMPENHO\n");
    printf("==================================================\n");

    /* ---- 1) Quantidade de elementos ---- */
    printf("\nQuantidade de elementos:\n");
    printf(" 1 - 10\n 2 - 100\n 3 - 1.000\n 4 - 10.000\n");
    tamanho = tamanhos[ler_opcao(1, 4) - 1];
    entrada = vetor_criar(tamanho);

    /* ---- 2) Inserir os elementos ou gerar automaticamente ---- */
    printf("\nComo inserir os %d elementos?\n", tamanho);
    printf(" 1 - Digitar os valores\n");
    printf(" 2 - Gerar automaticamente\n");
    if (ler_opcao(1, 2) == 1) {
        printf("\nDigite os %d valores inteiros:\n", tamanho);
        vetor_ler_teclado(entrada);
        disposicao = DISPOSICAO_DIGITADA;
    } else {
        disposicao = DISPOSICAO_ALEATORIA;   /* definida no passo 4 */
    }

    /* ---- 3) Algoritmo de ordenacao ---- */
    printf("\nAlgoritmo de ordenacao:\n");
    printf(" 1 - Insertion sort  (Grupo 1)\n");
    printf(" 2 - Quick sort      (Grupo 2)\n");
    printf(" 3 - Counting sort   (Grupo 3)\n");
    algoritmo = (Algoritmo) ler_opcao(1, 3);

    /* ---- 4) Disposicao dos valores (so quando gerados automaticamente) ---- */
    if (disposicao != DISPOSICAO_DIGITADA) {
        printf("\nDisposicao dos valores de entrada:\n");
        printf(" 1 - Ordenados de forma decrescente\n");
        printf(" 2 - Aleatorios\n");
        disposicao = (Disposicao) ler_opcao(1, 2);
        vetor_preencher(entrada, disposicao);
    }

    /* ---- 5) Apresenta o vetor de entrada (antes da ordenacao) ---- */
    printf("\n--------------------------------------------------\n");
    printf("Vetor de entrada (%d elementos, %s):\n",
           tamanho, nome_disposicao(disposicao));
    vetor_imprimir(entrada);

    /* ---- Ordena uma copia e apresenta os resultados ---- */
    ordenado = vetor_copiar(entrada);
    est = ordenar(ordenado, algoritmo);

    printf("\n--------------------------------------------------\n");
    printf("Vetor ordenado com %s:\n", nome_algoritmo(algoritmo));
    vetor_imprimir(ordenado);

    printf("\n--------------------------------------------------\n");
    printf("Resultados (%d elementos, entrada %s, %s):\n",
           tamanho, nome_disposicao(disposicao), nome_algoritmo(algoritmo));
    mostrar_estatisticas(est);
    printf("==================================================\n");

    vetor_destruir(ordenado);
    vetor_destruir(entrada);
    return 0;
}
