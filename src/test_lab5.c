#include "lab5.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;
static int checks;
static uint64_t rng = 0x0123456789ABCDEFULL;

static uint64_t next_rand(void)
{
    uint64_t z = (rng += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

#define CHECK(cond, ...)                                                   \
    do {                                                                   \
        ++checks;                                                          \
        if (!(cond)) {                                                     \
            ++failures;                                                    \
            if (failures <= 20) {                                          \
                printf("FAIL %s:%d: ", __FILE__, __LINE__);                \
                printf(__VA_ARGS__);                                       \
                printf("\n");                                              \
            }                                                              \
        }                                                                  \
    } while (0)

static int same(lab_result a, lab_result b)
{
    return a.status == b.status && a.value == b.value &&
           a.row == b.row && a.col == b.col;
}

static void check_array(size_t rows, size_t cols, int32_t *a)
{
    lab_result got = lab_absmax_asm(a, rows, cols);
    lab_result exp = lab_absmax_ref(a, rows, cols);

    CHECK(same(got, exp),
          "rows=%llu cols=%llu got(status=%d value=%d %llu,%llu) "
          "exp(status=%d value=%d %llu,%llu)",
          (unsigned long long)rows, (unsigned long long)cols,
          got.status, got.value,
          (unsigned long long)got.row, (unsigned long long)got.col,
          exp.status, exp.value,
          (unsigned long long)exp.row, (unsigned long long)exp.col);
}

static int32_t *alloc_test_array(size_t n)
{
    int32_t *p = n ? (int32_t *)malloc(n * sizeof(int32_t)) : NULL;

    if (n && !p) {
        printf("out of memory\n");
        exit(1);
    }
    return p;
}

static void test_sizes(void)
{
    size_t rows, cols, i;
    int32_t *a;

    for (rows = 0; rows <= 5; ++rows) {
        for (cols = 0; cols <= 5; ++cols) {
            size_t total = rows * cols;
            a = alloc_test_array(total);
            for (i = 0; i < total; ++i)
                a[i] = (int32_t)next_rand();
            check_array(rows, cols, a);
            free(a);
        }
    }
}

static void test_edges(void)
{
    int32_t a[] = { INT32_MIN, INT32_MAX, 0, -1, 5, -5 };
    int32_t b[] = { 5, -5, 3, 2 };
    lab_result r;

    check_array(2, 3, a);
    check_array(2, 2, b);

    r = lab_absmax_asm(a, 2, 3);
    CHECK(r.status == LAB_OK && r.value == INT32_MIN && r.row == 0 && r.col == 0,
          "INT32_MIN");

    r = lab_absmax_asm(b, 2, 2);
    CHECK(r.status == LAB_OK && r.value == 5 && r.row == 0 && r.col == 0,
          "first tie");

    r = lab_absmax_asm(NULL, 0, 0);
    CHECK(r.status == LAB_EEMPTY, "empty 0x0");
    r = lab_absmax_asm(NULL, 0, 5);
    CHECK(r.status == LAB_EEMPTY, "empty 0xn");
    r = lab_absmax_asm(NULL, 5, 0);
    CHECK(r.status == LAB_EEMPTY, "empty nx0");
    r = lab_absmax_asm(NULL, 2, 2);
    CHECK(r.status == LAB_EBADARG, "null");
    r = lab_absmax_asm(a, SIZE_MAX, 2);
    CHECK(r.status == LAB_EOVERFLOW, "overflow");
    CHECK(lab_absmax_ref(a, SIZE_MAX, 2).status == LAB_EOVERFLOW,
          "ref overflow");
}

static void test_random(void)
{
    int i;

    for (i = 0; i < 100000; ++i) {
        size_t rows = (size_t)(next_rand() % 21);
        size_t cols = (size_t)(next_rand() % 21);
        size_t total = rows * cols;
        size_t j;
        int32_t *a = alloc_test_array(total);

        for (j = 0; j < total; ++j)
            a[j] = (int32_t)next_rand();
        check_array(rows, cols, a);
        free(a);
    }
}

int main(void)
{
    test_sizes();
    test_edges();
    test_random();

    printf("checks=%d failures=%d\n", checks, failures);
    if (failures != 0) {
        printf("TESTS FAILED\n");
        return 1;
    }
    printf("all tests passed\n");
    return 0;
}
