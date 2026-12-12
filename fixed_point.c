
#include <stdio.h>
#include <stdint.h>
#include <limits.h>

// --------------------------------------------------
// 8.2. Денежный тип с масштабом 100
// --------------------------------------------------

typedef struct
{
    int64_t raw;
} Money;

// Выводим денежное значение с двумя знаками после запятой.
void money_print(Money value)
{
    int64_t whole = value.raw / 100;
    int64_t frac = value.raw % 100;

    if (frac < 0)
    {
        frac = -frac;
    }

    printf("%lld.%02lld",
           (long long)whole,
           (long long)frac);
}

// --------------------------------------------------
// 8.3. Тип Q16.16
// --------------------------------------------------

typedef struct
{
    int32_t raw;
} Q16_16;

// Преобразуем double в Q16.16.
// Возвращаем 1 при успехе и 0 при выходе за границы.
int q16_from_double(double value, Q16_16 *result)
{
    double scaled = value * 65536.0;

    if (scaled < (double)INT32_MIN ||
        scaled > (double)INT32_MAX)
    {
        return 0;
    }

    result->raw = (int32_t)scaled;

    return 1;
}

// Преобразуем Q16.16 обратно в double.
double q16_to_double(Q16_16 value)
{
    return (double)value.raw / 65536.0;
}

int main(void)
{
    // --------------------------------------------------
    // 8.1. Особенности float и double
    // --------------------------------------------------

    printf("=== 8.1. Числа с плавающей точкой ===\n");

    double a = 0.1;
    double b = 0.2;
    double sum = a + b;

    printf("0.1 + 0.2 = %.17f\n", sum);

    printf("Причина: некоторые десятичные дроби ");
    printf("нельзя точно представить в двоичной системе.\n");

    // --------------------------------------------------
    // 8.2. Денежный тип с масштабом 100
    // --------------------------------------------------

    printf("\n=== 8.2. Денежный тип ===\n");

    Money price = {12345};
    Money second_price = {2500};

    printf("Первая сумма: ");
    money_print(price);
    printf("\n");

    printf("Вторая сумма: ");
    money_print(second_price);
    printf("\n");

    // Сложение выполняется над целочисленными значениями raw.
    Money total = {price.raw + second_price.raw};

    printf("Сумма: ");
    money_print(total);
    printf("\n");

    // --------------------------------------------------
    // 8.3. Q16.16 и преобразования
    // --------------------------------------------------

    printf("\n=== 8.3. Формат Q16.16 ===\n");

    Q16_16 number;

    double original = 12.5;

    if (q16_from_double(original, &number))
    {
        printf("Исходное значение: %.6f\n", original);
        printf("Значение raw: %d\n", number.raw);
        printf("После преобразования обратно: %.6f\n",
               q16_to_double(number));
    }
    else
    {
        printf("Ошибка преобразования числа.\n");
    }

    // Проверяем граничные значения формата Q16.16.
    printf("\nПроверка граничных значений:\n");

    double test_values[] =
    {
        -32768.0,
        32767.9999847412109375,
        32768.0
    };

    for (size_t i = 0;
         i < sizeof test_values / sizeof test_values[0];
         ++i)
    {
        Q16_16 test;

        printf("Число %.10f: ", test_values[i]);

        if (q16_from_double(test_values[i], &test))
        {
            printf("успешно, raw = %d\n", test.raw);
        }
        else
        {
            printf("выход за границы типа Q16.16\n");
        }
    }

    return 0;
}
