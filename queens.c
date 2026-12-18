#include <stdio.h>
#include <stdlib.h>
#include "queens.h"

/* ------------------------------------------------------------------ */
/* Общее: вывод                                                        */
/* ------------------------------------------------------------------ */

static void print_placement(const int *q, int k)
{
    for (int i = 0; i < k; i++)
        printf("%3d", q[i]);
    printf("\n");
}

void print_board(const int *q, int k)
{
    for (int r = 0; r < k; r++) {
        for (int c = 1; c <= k; c++)
            printf("%s", q[r] == c ? " Q" : " .");
        printf("\n");
    }
}

/* ------------------------------------------------------------------ */
/* Способ 1: "в лоб" с матрицей                                        */
/* ------------------------------------------------------------------ */

typedef struct {
    int  k;
    int *board;      /* матрица k x k в одном массиве: board[r * k + c], 1 - ферзь */
    int *q;          /* q[r] - столбец (1..k) ферзя в строке r, для вывода */
    long count;
    int  print;
} MatrixCtx;

#define CELL(ctx, r, c) ((ctx)->board[(r) * (ctx)->k + (c)])

/* Проверка клетки (row, col): просматриваем матрицу - столбец вверх
   и две диагонали вверх. Ферзи стоят только в строках выше row. */
static int matrix_is_safe(const MatrixCtx *ctx, int row, int col)
{
    for (int r = row - 1; r >= 0; r--) {
        if (CELL(ctx, r, col))
            return 0;                               /* тот же столбец */
        int d = row - r;
        if (col - d >= 0 && CELL(ctx, r, col - d))
            return 0;                               /* диагональ влево-вверх */
        if (col + d < ctx->k && CELL(ctx, r, col + d))
            return 0;                               /* диагональ вправо-вверх */
    }
    return 1;
}

static void matrix_place(MatrixCtx *ctx, int row)
{
    if (row == ctx->k) {
        ctx->count++;
        if (ctx->print)
            print_placement(ctx->q, ctx->k);
        return;
    }
    for (int col = 0; col < ctx->k; col++) {
        if (matrix_is_safe(ctx, row, col)) {
            CELL(ctx, row, col) = 1;
            ctx->q[row] = col + 1;
            matrix_place(ctx, row + 1);
            CELL(ctx, row, col) = 0;                /* возврат */
        }
    }
}

long solve_matrix(int k, int print)
{
    if (k < 1)
        return -1;

    MatrixCtx ctx;
    ctx.k = k;
    ctx.count = 0;
    ctx.print = print;
    ctx.board = calloc((size_t)k * (size_t)k, sizeof(int));
    ctx.q = calloc((size_t)k, sizeof(int));
    if (!ctx.board || !ctx.q) {
        free(ctx.board);
        free(ctx.q);
        return -1;
    }

    matrix_place(&ctx, 0);

    free(ctx.board);
    free(ctx.q);
    return ctx.count;
}

/* ------------------------------------------------------------------ */
/* Способ 2: алгоритм из лекции 6 (бэктрекинг с отсечением)            */
/*                                                                     */
/*  S[i]   - занят ли столбец i                                        */
/*  R[j-i] - занята ли "правая" диагональ (столбец - строка)           */
/*  L[j+i] - занята ли "левая" диагональ (столбец + строка)            */
/*  Q[j]   - в какой строке стоит ферзь столбца j                      */
/*                                                                     */
/*  В лекции перебирают столбцы j = 1..n, а внутри - строки i = 1..n.  */
/*  Здесь сохранена та же схема и те же обозначения.                   */
/* ------------------------------------------------------------------ */

static int  *S, *R, *L, *Q;     /* R и L - со смещением, см. lec_alloc */
static int   n;
static long  ch;
static int   do_print;

/* Индексы: R[j-i] лежит в [-(n-1) .. n-1], L[j+i] - в [2 .. 2n].
   Храним их в массивах со сдвигом: R_OFF и L_OFF. */
#define R_AT(d) R[(d) + (n - 1)]
#define L_AT(s) L[(s)]

static void queen(int j)
{
    for (int i = 1; i <= n; i++) {
        if (S[i] == 0 && R_AT(j - i) == 0 && L_AT(j + i) == 0) {
            S[i] = 1;  R_AT(j - i) = 1;  L_AT(j + i) = 1;  Q[j] = i;
            if (j == n) {
                ch++;
                if (do_print) {
                    for (int k = 1; k <= n; k++)
                        printf("%3d", Q[k]);
                    printf("\n");
                }
            } else {
                queen(j + 1);
            }
            S[i] = 0;  R_AT(j - i) = 0;  L_AT(j + i) = 0;   /* возврат */
        }
    }
}

long solve_lecture(int k, int print)
{
    if (k < 1)
        return -1;

    n = k;
    ch = 0;
    do_print = print;

    S = calloc((size_t)n + 1, sizeof(int));          /* 1..n       */
    Q = calloc((size_t)n + 1, sizeof(int));          /* 1..n       */
    R = calloc((size_t)(2 * n - 1), sizeof(int));    /* -(n-1)..n-1 */
    L = calloc((size_t)(2 * n + 1), sizeof(int));    /* 2..2n      */
    if (!S || !Q || !R || !L) {
        free(S); free(Q); free(R); free(L);
        return -1;
    }

    queen(1);

    free(S); free(Q); free(R); free(L);
    return ch;
}
