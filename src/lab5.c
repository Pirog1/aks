#include "lab5.h"

#include <string.h>

/*
 * Эталон на C. Для INT32_MIN используем int64_t, потому что
 * abs(INT32_MIN) в int32_t — неопределённое поведение.
 */
lab_result lab_absmax_ref(const int32_t *a, size_t rows, size_t cols)
{
    lab_result r = { 0, LAB_OK, 0, 0 };
    uint32_t best = 0;
    size_t i, j;

    if (rows == 0 || cols == 0) {
        r.status = LAB_EEMPTY;
        return r;
    }
    if (!a) {
        r.status = LAB_EBADARG;
        return r;
    }
    if (rows > SIZE_MAX / cols) {
        r.status = LAB_EOVERFLOW;
        return r;
    }

    for (i = 0; i < rows; ++i) {
        for (j = 0; j < cols; ++j) {
            int32_t x = a[i * cols + j];
            uint32_t mag = x < 0 ? (uint32_t)(-(int64_t)x) : (uint32_t)x;

            if (mag > best) {
                best = mag;
                r.value = x;
                r.row = i;
                r.col = j;
            }
        }
    }
    return r;
}

const char *lab_impl_name(int impl)
{
    switch (impl) {
    case LAB_IMPL_ASM: return "asm";
    case LAB_IMPL_REF: return "ref";
    default:           return "?";
    }
}

int lab_parse_impl(const char *s)
{
    if (strcmp(s, "asm") == 0)
        return LAB_IMPL_ASM;
    if (strcmp(s, "ref") == 0)
        return LAB_IMPL_REF;
    return -1;
}
