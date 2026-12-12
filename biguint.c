
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// 10.1. Структура большого целого числа.
typedef struct
{
    uint32_t *limbs;
    size_t size;
    size_t capacity;
} BigUInt;

// Инициализация числа.
void biguint_init(BigUInt *a)
{
    a->limbs = NULL;
    a->size = 0;
    a->capacity = 0;
}

// Освобождение памяти.
void biguint_free(BigUInt *a)
{
    free(a->limbs);
    biguint_init(a);
}

// Выделение памяти.
int biguint_reserve(BigUInt *a, size_t capacity)
{
    if (capacity <= a->capacity)
        return 1;

    if (capacity > SIZE_MAX / sizeof(uint32_t))
        return 0;

    uint32_t *temp = realloc(
        a->limbs,
        capacity * sizeof(uint32_t)
    );

    if (temp == NULL)
        return 0;

    a->limbs = temp;
    a->capacity = capacity;
    return 1;
}

// Удаление нулевых старших блоков.
void biguint_normalize(BigUInt *a)
{
    while (a->size > 1 && a->limbs[a->size - 1] == 0)
        a->size--;
}

// Создание числа из uint64_t.
int biguint_from_u64(BigUInt *a, uint64_t value)
{
    if (!biguint_reserve(a, 2))
        return 0;

    a->limbs[0] = (uint32_t)value;
    a->limbs[1] = (uint32_t)(value >> 32);
    a->size = a->limbs[1] ? 2 : 1;

    return 1;
}

// Копирование числа.
int biguint_copy(BigUInt *result, const BigUInt *a)
{
    if (result == a)
        return 1;

    if (!biguint_reserve(result, a->size))
        return 0;

    memcpy(result->limbs, a->limbs,
           a->size * sizeof(uint32_t));

    result->size = a->size;
    return 1;
}

// Сравнение двух чисел.
int biguint_compare(const BigUInt *a, const BigUInt *b)
{
    if (a->size != b->size)
        return a->size > b->size ? 1 : -1;

    for (size_t i = a->size; i > 0; i--)
    {
        if (a->limbs[i - 1] != b->limbs[i - 1])
            return a->limbs[i - 1] > b->limbs[i - 1] ? 1 : -1;
    }

    return 0;
}

// Вывод числа в шестнадцатеричном виде.
void biguint_print_hex(const BigUInt *a)
{
    if (a->size == 0)
    {
        printf("0");
        return;
    }

    printf("%X", a->limbs[a->size - 1]);

    for (size_t i = a->size - 1; i > 0; i--)
        printf("%08X", a->limbs[i - 1]);
}

// 10.2. Сложение.
int biguint_add(BigUInt *r, const BigUInt *a, const BigUInt *b)
{
    size_t n = a->size > b->size ? a->size : b->size;

    if (!biguint_reserve(r, n + 1))
        return 0;

    uint64_t carry = 0;

    for (size_t i = 0; i < n; i++)
    {
        uint64_t x = i < a->size ? a->limbs[i] : 0;
        uint64_t y = i < b->size ? b->limbs[i] : 0;

        uint64_t sum = x + y + carry;

        r->limbs[i] = (uint32_t)sum;
        carry = sum >> 32;
    }

    r->size = n;

    if (carry)
        r->limbs[r->size++] = (uint32_t)carry;

    return 1;
}

// 10.3. Вычитание при условии a >= b.
int biguint_sub(BigUInt *r, const BigUInt *a, const BigUInt *b)
{
    if (biguint_compare(a, b) < 0)
        return 0;

    if (!biguint_reserve(r, a->size))
        return 0;

    uint64_t borrow = 0;

    for (size_t i = 0; i < a->size; i++)
    {
        uint64_t x = a->limbs[i];
        uint64_t y = (i < b->size ? b->limbs[i] : 0) + borrow;

        if (x < y)
        {
            r->limbs[i] = (uint32_t)((UINT64_C(1) << 32) + x - y);
            borrow = 1;
        }
        else
        {
            r->limbs[i] = (uint32_t)(x - y);
            borrow = 0;
        }
    }

    r->size = a->size;
    biguint_normalize(r);

    return 1;
}

// 10.4. Школьное умножение O(n^2).
int biguint_multiply(BigUInt *r, const BigUInt *a, const BigUInt *b)
{
    if (a->size == 0 || b->size == 0)
        return biguint_from_u64(r, 0);

    if (a->size > SIZE_MAX - b->size)
        return 0;

    size_t n = a->size + b->size;

    if (!biguint_reserve(r, n))
        return 0;

    memset(r->limbs, 0, n * sizeof(uint32_t));
    r->size = n;

    for (size_t i = 0; i < a->size; i++)
    {
        uint64_t carry = 0;

        for (size_t j = 0; j < b->size; j++)
        {
            uint64_t product =
                (uint64_t)a->limbs[i] * b->limbs[j]
                + r->limbs[i + j] + carry;

            r->limbs[i + j] = (uint32_t)product;
            carry = product >> 32;
        }

        r->limbs[i + b->size] = (uint32_t)carry;
    }

    biguint_normalize(r);
    return 1;
}

// Вспомогательная функция: умножение на 2.
int biguint_double(BigUInt *a)
{
    return biguint_add(a, a, a);
}

// 10.5. Вычисление степени двойки.
int print_power(unsigned int power)
{
    BigUInt a;
    biguint_init(&a);

    if (!biguint_from_u64(&a, 1))
        return 0;

    for (unsigned int i = 0; i < power; i++)
    {
        if (!biguint_double(&a))
        {
            biguint_free(&a);
            return 0;
        }
    }

    printf("2^%u =\n", power);
    biguint_print_hex(&a);
    printf("\n\n");

    biguint_free(&a);
    return 1;
}

int main(void)
{
    printf("=== Раздел 10. BigUInt ===\n");

    // Проверяем сложение.
    BigUInt a, b, result;

    biguint_init(&a);
    biguint_init(&b);
    biguint_init(&result);

    if (!biguint_from_u64(&a, 1000) ||
        !biguint_from_u64(&b, 500) ||
        !biguint_add(&result, &a, &b))
    {
        printf("Ошибка сложения.\n");
        goto cleanup;
    }

    printf("1000 + 500 = ");
    biguint_print_hex(&result);
    printf("\n");

    // Проверяем вычитание.
    if (!biguint_sub(&result, &a, &b))
    {
        printf("Ошибка вычитания.\n");
        goto cleanup;
    }

    printf("1000 - 500 = ");
    biguint_print_hex(&result);
    printf("\n");

    // Проверяем умножение.
    if (!biguint_multiply(&result, &a, &b))
    {
        printf("Ошибка умножения.\n");
        goto cleanup;
    }

    printf("1000 * 500 = ");
    biguint_print_hex(&result);
    printf("\n");

    printf("\nДля сложения используется uint64_t,\n");
    printf("поскольку сумма двух блоков может требовать 33 бита.\n");

    // Проверочные значения из методички.
    printf("\n=== Проверочные степени двойки ===\n");

    if (!print_power(304) ||
        !print_power(4096) ||
        !print_power(16384))
    {
        printf("Ошибка вычисления степени.\n");
    }

cleanup:
    biguint_free(&a);
    biguint_free(&b);
    biguint_free(&result);

    printf("\nПамять освобождена.\n");

    return 0;
}
