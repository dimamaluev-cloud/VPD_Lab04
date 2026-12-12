
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <ctype.h>

// Узел двусвязного списка для хранения одной цифры.
typedef struct Digit
{
    uint8_t value;
    struct Digit *prev;
    struct Digit *next;
} Digit;

// Структура для хранения начала и конца числа.
typedef struct
{
    Digit *head;
    Digit *tail;
} BigDecimal;

// Добавление цифры в конец списка.
int add_end(BigDecimal *number, uint8_t value)
{
    Digit *digit = malloc(sizeof(Digit));

    if (digit == NULL)
    {
        return 0;
    }

    digit->value = value;
    digit->next = NULL;
    digit->prev = number->tail;

    if (number->tail != NULL)
    {
        number->tail->next = digit;
    }
    else
    {
        number->head = digit;
    }

    number->tail = digit;

    return 1;
}

// Добавление цифры в начало списка.
int add_begin(BigDecimal *number, uint8_t value)
{
    Digit *digit = malloc(sizeof(Digit));

    if (digit == NULL)
    {
        return 0;
    }

    digit->value = value;
    digit->prev = NULL;
    digit->next = number->head;

    if (number->head != NULL)
    {
        number->head->prev = digit;
    }
    else
    {
        number->tail = digit;
    }

    number->head = digit;

    return 1;
}

// Создание числа из строки.
int create_from_string(BigDecimal *number, const char *text)
{
    number->head = NULL;
    number->tail = NULL;

    for (size_t i = 0; text[i] != '\0'; ++i)
    {
        // Проверяем, что символ является цифрой.
        if (!isdigit((unsigned char)text[i]))
        {
            return 0;
        }

        uint8_t value = (uint8_t)(text[i] - '0');

        if (!add_end(number, value))
        {
            return 0;
        }
    }

    return number->head != NULL;
}

// Вывод числа слева направо.
void print_forward(const BigDecimal *number)
{
    Digit *current = number->head;

    while (current != NULL)
    {
        printf("%u", current->value);
        current = current->next;
    }

    printf("\n");
}

// Вывод числа справа налево.
void print_backward(const BigDecimal *number)
{
    Digit *current = number->tail;

    while (current != NULL)
    {
        printf("%u", current->value);
        current = current->prev;
    }

    printf("\n");
}

// Освобождение памяти всех узлов.
void free_number(BigDecimal *number)
{
    Digit *current = number->head;

    while (current != NULL)
    {
        Digit *next = current->next;
        free(current);
        current = next;
    }

    number->head = NULL;
    number->tail = NULL;
}

int main(void)
{
    BigDecimal number = {NULL, NULL};

    printf("=== Создание числа из строки ===\n");

    if (!create_from_string(&number, "123456789"))
    {
        printf("Ошибка создания числа.\n");
        free_number(&number);
        return 1;
    }

    printf("Исходное число: ");
    print_forward(&number);

    printf("\n=== Добавление цифр ===\n");

    // Добавляем цифру 9 в начало.
    if (!add_begin(&number, 9))
    {
        printf("Ошибка выделения памяти.\n");
        free_number(&number);
        return 1;
    }

    // Добавляем цифру 0 в конец.
    if (!add_end(&number, 0))
    {
        printf("Ошибка выделения памяти.\n");
        free_number(&number);
        return 1;
    }

    printf("После добавления цифр: ");
    print_forward(&number);

    printf("\n=== Обход слева направо ===\n");
    print_forward(&number);

    printf("=== Обход справа налево ===\n");
    print_backward(&number);

    // Оцениваем размер одного узла.
    printf("\n=== Размер узла ===\n");
    printf("Размер одного узла: %zu байт\n", sizeof(Digit));

    printf("\n=== Локальность памяти ===\n");
    printf("Каждый узел выделяется отдельно.\n");
    printf("Узлы могут находиться в разных местах памяти.\n");
    printf("Переходы по указателям ухудшают локальность доступа.\n");
    printf("Поэтому последовательный массив обычно лучше использует кеш процессора.\n");

    // Освобождаем память списка.
    free_number(&number);

    printf("\nПамять всех узлов освобождена.\n");

    return 0;
}
