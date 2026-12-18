#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "queens.h"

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
