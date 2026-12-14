#include "lab5.h"

#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifndef LAB_IMPL_DEFAULT
#define LAB_IMPL_DEFAULT LAB_IMPL_ASM
#endif
#ifndef LAB_DATA_DEFAULT
#define LAB_DATA_DEFAULT 0
#endif

static uint64_t rng_state;

static uint64_t splitmix64(void)
{
    uint64_t z = (rng_state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

static int32_t rnd_range(int32_t lo, int32_t hi)
{
    uint64_t range = (uint64_t)((int64_t)hi - (int64_t)lo + 1);
    return (int32_t)((int64_t)lo + (int64_t)(splitmix64() % range));
}

static uint64_t default_seed(void)
{
    uint64_t s = (uint64_t)time(NULL);
    return s ? s : 1;
}

static int parse_u64(const char *s, uint64_t *v)
{
    char *end = NULL;
    unsigned long long x;

    if (!s || !*s || *s == '-')
        return -1;
    errno = 0;
    x = strtoull(s, &end, 0);
    if (errno != 0 || *end != '\0')
        return -1;
    *v = (uint64_t)x;
    return 0;
}

static int parse_size(const char *s, size_t *v)
{
    uint64_t x;
    if (parse_u64(s, &x) != 0)
        return -1;
    *v = (size_t)x;
    return 0;
}

static int parse_i32(const char *s, int32_t *v)
{
    char *end = NULL;
    long long x;

    if (!s || !*s)
        return -1;
    errno = 0;
    x = strtoll(s, &end, 0);
    if (errno != 0 || *end != '\0' || x < INT32_MIN || x > INT32_MAX)
        return -1;
    *v = (int32_t)x;
    return 0;
}

static int32_t *alloc_array(size_t n)
{
    int32_t *p = (int32_t *)malloc((n ? n : 1) * sizeof(int32_t));
    if (!p) {
        fprintf(stderr, "lab5: не хватает памяти\n");
        exit(4);
    }
    return p;
}

static int load_array(FILE *f, int32_t **a, size_t *rows, size_t *cols)
{
    unsigned long long r, c;
    long long v;
    size_t total, i;

    if (fscanf(f, "%llu %llu", &r, &c) != 2)
        return -1;
    if (r > (unsigned long long)SIZE_MAX || c > (unsigned long long)SIZE_MAX)
        return -1;
    if (r && c > (unsigned long long)(SIZE_MAX / r))
        return -1;
    if (r * c > (unsigned long long)(SIZE_MAX / sizeof(int32_t)))
        return -1;

    *rows = (size_t)r;
    *cols = (size_t)c;
    total = *rows * *cols;
    if (total == 0) {
        *a = NULL;
        return 0;
    }
    *a = alloc_array(total);
    if (!*a)
        return -1;

    for (i = 0; i < total; ++i) {
        if (fscanf(f, "%lld", &v) != 1 || v < INT32_MIN || v > INT32_MAX) {
            free(*a);
            *a = NULL;
            return -1;
        }
        (*a)[i] = (int32_t)v;
    }
    return 0;
}

static const char *status_name(int32_t s)
{
    switch (s) {
    case LAB_OK:        return "OK";
    case LAB_EBADARG:   return "EBADARG";
    case LAB_EEMPTY:    return "EEMPTY";
    case LAB_EOVERFLOW: return "EOVERFLOW";
    default:            return "?";
    }
}

static void usage(FILE *out)
{
    fprintf(out,
        "lab5: N=%d, вариант %d — максимум |x| в двумерном int32\n"
        "Использование: lab5 [опции]\n"
        "  -r N       строк (10)\n"
        "  -c N       столбцов (10)\n"
        "  -s SEED    зерно ГПСЧ\n"
        "  -a MIN     минимум диапазона (-1000)\n"
        "  -b MAX     максимум диапазона (1000)\n"
        "  -i IMPL    asm | ref\n"
        "  -f FILE    вход из файла: rows cols, затем значения\n"
        "     --stdin вход из stdin\n"
        "  -h, --help\n"
        "     --version\n",
        LAB_N, LAB_VARIANT);
}

static void print_matrix(const int32_t *a, size_t rows, size_t cols)
{
    size_t i, j;

    printf("input %llu x %llu:\n",
           (unsigned long long)rows, (unsigned long long)cols);
    for (i = 0; i < rows; ++i) {
        for (j = 0; j < cols; ++j) {
            if (j)
                putchar(' ');
            printf("%d", a[i * cols + j]);
        }
        putchar('\n');
    }
}

int main(int argc, char **argv)
{
    size_t rows = 10, cols = 10, total, i;
    int32_t lo = -1000, hi = 1000;
    int impl = LAB_IMPL_DEFAULT;
    int data = LAB_DATA_DEFAULT;
    int seed_set = 0;
    uint64_t seed = 0;
    const char *file = NULL;
    int32_t *a = NULL;
    lab_result r;
    int k;

    for (k = 1; k < argc; ++k) {
        const char *arg = argv[k];

        if (!strcmp(arg, "-h") || !strcmp(arg, "--help")) {
            usage(stdout);
            return 0;
        }
        if (!strcmp(arg, "--version")) {
            printf("lab5: N=%d, вариант %d\n", LAB_N, LAB_VARIANT);
            printf("build: impl=%s\n", lab_impl_name(LAB_IMPL_DEFAULT));
            return 0;
        }
        if (!strcmp(arg, "--stdin")) {
            data = 2;
            file = NULL;
            continue;
        }
        if (!strcmp(arg, "-r")) {
            if (++k >= argc || parse_size(argv[k], &rows) != 0)
                return 2;
            continue;
        }
        if (!strcmp(arg, "-c")) {
            if (++k >= argc || parse_size(argv[k], &cols) != 0)
                return 2;
            continue;
        }
        if (!strcmp(arg, "-s")) {
            if (++k >= argc || parse_u64(argv[k], &seed) != 0)
                return 2;
            seed_set = 1;
            continue;
        }
        if (!strcmp(arg, "-a")) {
            if (++k >= argc || parse_i32(argv[k], &lo) != 0)
                return 2;
            continue;
        }
        if (!strcmp(arg, "-b")) {
            if (++k >= argc || parse_i32(argv[k], &hi) != 0)
                return 2;
            continue;
        }
        if (!strcmp(arg, "-i")) {
            if (++k >= argc || (impl = lab_parse_impl(argv[k])) < 0)
                return 2;
            continue;
        }
        if (!strcmp(arg, "-f")) {
            if (++k >= argc)
                return 2;
            file = argv[k];
            data = 1;
            continue;
        }
        fprintf(stderr, "lab5: неизвестный аргумент '%s'\n", arg);
        return 2;
    }

    if (lo > hi) {
        fprintf(stderr, "lab5: -a больше -b\n");
        return 2;
    }
    if (data == 1 && !file)
        return 2;

    if (data == 1 || data == 2) {
        FILE *f = (data == 2 || !strcmp(file, "-")) ? stdin : fopen(file, "r");
        if (!f) {
            fprintf(stderr, "lab5: не открыть '%s'\n", file);
            return 2;
        }
        if (load_array(f, &a, &rows, &cols) != 0) {
            fprintf(stderr, "lab5: плохой файл\n");
            if (f != stdin)
                fclose(f);
            return 2;
        }
        if (f != stdin)
            fclose(f);
    } else {
        if (!seed_set)
            seed = default_seed();
        if (seed == 0)
            seed = 1;
        printf("seed=%llu\n", (unsigned long long)seed);
        rng_state = seed;

        if (rows && cols > SIZE_MAX / rows) {
            fprintf(stderr, "lab5: переполнение размера\n");
            return 2;
        }
        total = rows * cols;
        if (total > SIZE_MAX / sizeof(int32_t))
            return 2;
        a = total ? alloc_array(total) : NULL;
        for (i = 0; i < total; ++i)
            a[i] = rnd_range(lo, hi);
    }

    print_matrix(a, rows, cols);

    if (impl == LAB_IMPL_ASM)
        r = lab_absmax_asm(a, rows, cols);
    else
        r = lab_absmax_ref(a, rows, cols);

    printf("N=%d variant=%d impl=%s rows=%llu cols=%llu\n",
           LAB_N, LAB_VARIANT, lab_impl_name(impl),
           (unsigned long long)rows, (unsigned long long)cols);
    printf("status=%s value=%d row=%llu col=%llu\n",
           status_name(r.status), r.value,
           (unsigned long long)r.row, (unsigned long long)r.col);

    free(a);
    return 0;
}
