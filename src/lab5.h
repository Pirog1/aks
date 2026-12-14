#ifndef LAB5_H
#define LAB5_H

#include <stddef.h>
#include <stdint.h>

/* N — номер в списке группы; N = 6, вариант 6. */
#ifndef LAB_N
#define LAB_N 6
#endif

#define LAB_VARIANT 6

enum {
    LAB_OK = 0,
    LAB_EBADARG = -1,
    LAB_EEMPTY = -2,
    LAB_EOVERFLOW = -3
};

enum {
    LAB_IMPL_ASM = 0,
    LAB_IMPL_REF = 1
};

/*
 * Результат поиска максимума по модулю.
 * Возвращается по значению; на x86-64 структура 24 байта возвращается
 * через скрытый указатель (System V AMD64 ABI).
 */
typedef struct {
    int32_t value;   /* сам элемент */
    int32_t status;  /* LAB_OK, LAB_EEMPTY, LAB_EBADARG, LAB_EOVERFLOW */
    size_t row;      /* строка */
    size_t col;      /* столбец */
} lab_result;

_Static_assert(sizeof(lab_result) == 24, "lab_result must be 24 bytes");
_Static_assert(offsetof(lab_result, value) == 0, "value offset");
_Static_assert(offsetof(lab_result, status) == 4, "status offset");
_Static_assert(offsetof(lab_result, row) == 8, "row offset");
_Static_assert(offsetof(lab_result, col) == 16, "col offset");

lab_result lab_absmax_asm(const int32_t *a, size_t rows, size_t cols);
lab_result lab_absmax_ref(const int32_t *a, size_t rows, size_t cols);

const char *lab_impl_name(int impl);
int lab_parse_impl(const char *s);

#endif
