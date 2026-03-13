#include <stdint.h>
#include <stdio.h>
#include <time.h>

#pragma pack(push, 1)
typedef struct {
    char c;
    int i; // невыровнено
} unaligned_t;
#pragma pack(pop)

typedef struct {
    int i;
    char c;
} aligned_t;


int get_unaligned(const unaligned_t *p) {
    return p->i;
}

int get_aligned(const aligned_t *p) {
    return p->i;
}

#define ITER 100000000

int main() {
    unaligned_t u = {.c = 'x', .i = 123};
    aligned_t a = {.c = 'y', .i = 456};

    volatile int sum = 0;
    clock_t start, end;

    start = clock();
    for (int k = 0; k < ITER; k++)
        sum += u.i;  // невыровненный доступ
    end = clock();
    double t_unaligned = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int k = 0; k < ITER; k++)
        sum += a.i;  // выровненный доступ
    end = clock();
    double t_aligned = (double)(end - start) / CLOCKS_PER_SEC;

    printf("unaligned: %f s, aligned: %f s\n", t_unaligned, t_aligned);
    printf("sum=%d\n", sum);

    return 0;
}
