#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Задача о K ферзях на доске K x K.
 * Весь код лабораторной работы №5 в одном файле: queens.h + queens.c + main.c.
 *
 * Обе функции решения:
 *   - находят ВСЕ расстановки K ферзей, при которых они не бьют друг друга;
 *   - возвращают количество расстановок (или -1 при ошибке: K < 1 / нет памяти);
 *   - если print != 0, печатают каждую расстановку в виде номеров столбцов по строкам.
 */

/* Способ 1: "в лоб" с использованием матрицы (доска хранится как K x K). */
long solve_matrix(int k, int print);

/* Способ 2: алгоритм из лекции 6 Костюка Ю.Л. (бэктрекинг с массивами занятых столбцов и диагоналей). */
long solve_lecture(int k, int print);

/* Печать доски K x K по расстановке q[0..k-1] (q[j] - столбец ферзя в строке j, 1..k). */
void print_board(const int *q, int k);

/* ================= queens.c ================= */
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

/* ================= main.c ================= */
/* Если K больше порога, все расстановки не печатаем (их тысячи),
   а выводим только количество. */
#define PRINT_LIMIT 10

static int read_k(int argc, char **argv, int *k)
{
    char *end = NULL;
    long v;

    if (argc >= 2) {
        v = strtol(argv[1], &end, 10);
        if (*end != '\0')
            return 0;
    } else {
        printf("Введите K (количество ферзей, доска K x K): ");
        if (scanf("%ld", &v) != 1)
            return 0;
    }
    if (v < 1 || v > 20)
        return 0;
    *k = (int)v;
    return 1;
}

int main(int argc, char **argv)
{
    int k;
    if (!read_k(argc, argv, &k)) {
        fprintf(stderr, "Ошибка: K должно быть целым числом от 1 до 20.\n");
        return 1;
    }

    int print = (k <= PRINT_LIMIT);
    if (!print)
        printf("K > %d: расстановки не печатаются, только количество.\n\n", PRINT_LIMIT);

    printf("=== Способ 1: перебор с матрицей ===\n");
    clock_t t0 = clock();
    long c1 = solve_matrix(k, print);
    double t1 = (double)(clock() - t0) / CLOCKS_PER_SEC;
    printf("Количество расстановок: %ld, время: %.3f с\n\n", c1, t1);

    printf("=== Способ 2: алгоритм из лекций Костюка Ю.Л. ===\n");
    t0 = clock();
    long c2 = solve_lecture(k, print);
    double t2 = (double)(clock() - t0) / CLOCKS_PER_SEC;
    printf("Количество расстановок: %ld, время: %.3f с\n\n", c2, t2);

    if (c1 < 0 || c2 < 0) {
        fprintf(stderr, "Ошибка выполнения (нехватка памяти).\n");
        return 1;
    }
    if (c1 != c2) {
        fprintf(stderr, "ОШИБКА: способы дали разное количество решений!\n");
        return 2;
    }
    printf("Оба способа дали одинаковый результат: %ld\n", c1);
    return 0;
}
