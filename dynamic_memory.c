
#include <stdio.h>
#include <stdlib.h>

// ==========================================
// 4.1. ДЛИТЕЛЬНОСТЬ ХРАНЕНИЯ
// ==========================================

// Статическая переменная
int static_number = 100;

void storage_example(void)
{
    // Автоматическая локальная переменная
    int automatic_number = 10;

    // Выделяем память для одного числа
    int *dynamic_number = malloc(sizeof *dynamic_number);

    if (dynamic_number == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    *dynamic_number = 50;

    printf("\n4.1. Длительность хранения\n");
    printf("Автоматическая переменная: %d\n", automatic_number);
    printf("Статическая переменная: %d\n", static_number);
    printf("Выделенная память: %d\n", *dynamic_number);

    // Освобождаем память
    free(dynamic_number);
}


// ==========================================
// 4.2. MALLOC() И FREE()
// ==========================================

void malloc_example(void)
{
    size_t n;

    printf("\n4.2. Введите количество элементов: ");

    // Проверяем правильность ввода
    if (scanf("%zu", &n) != 1 || n == 0)
    {
        printf("Неверное количество элементов!\n");
        return;
    }

    // Выделяем память для массива
    int *data = malloc(n * sizeof *data);

    if (data == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    // Заполняем массив квадратами чисел
    for (size_t i = 0; i < n; ++i)
    {
        data[i] = (int)(i * i);
    }

    // Выводим элементы массива
    printf("Элементы массива: ");

    for (size_t i = 0; i < n; ++i)
    {
        printf("%d ", data[i]);
    }

    printf("\n");

    // Освобождаем память
    free(data);
    data = NULL;

    printf("Память освобождена.\n");
}


// ==========================================
// 4.3. MALLOC() И CALLOC()
// ==========================================

void calloc_example(void)
{
    size_t n = 5;

    // Выделяем два блока одинакового размера
    int *first = malloc(n * sizeof *first);
    int *second = calloc(n, sizeof *second);

    // Проверяем выделение памяти
    if (first == NULL || second == NULL)
    {
        printf("Ошибка выделения памяти!\n");

        free(first);
        free(second);

        return;
    }

    printf("\n4.3. Сравнение malloc() и calloc()\n");

    printf("Оба блока рассчитаны на %zu целых чисел.\n", n);

    // Не читаем значения из malloc,
    // так как память не инициализирована.
    printf("malloc(): память не инициализируется.\n");

    // calloc заполняет выделенную память нулевыми байтами.
    printf("calloc(): память заполняется нулевыми байтами.\n");

    // Освобождаем память
    free(first);
    free(second);
}


// ==========================================
// 4.6. GOTO CLEANUP
// ==========================================

int process(const char *name)
{
    int result = 1;

    FILE *file = NULL;
    int *data = NULL;

    // Открываем файл
    file = fopen(name, "r");

    if (file == NULL)
    {
        goto cleanup;
    }

    // Выделяем память для 304 чисел
    data = malloc(304 * sizeof *data);

    if (data == NULL)
    {
        goto cleanup;
    }

    // Заполняем массив числами
    for (int i = 0; i < 304; ++i)
    {
        data[i] = i;
    }

    printf("\n4.6. Единая точка очистки ресурсов\n");
    printf("Первый элемент: %d\n", data[0]);
    printf("Последний элемент: %d\n", data[303]);

    result = 0;

cleanup:

    // Освобождаем память
    free(data);

    // Закрываем файл, если он был открыт
    if (file != NULL)
    {
        fclose(file);
    }

    printf("Очистка ресурсов завершена.\n");

    return result;
}


// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ
// ==========================================

int main(void)
{
    storage_example();

    malloc_example();

    calloc_example();

    process("dynamic_memory.c");

    printf("\nПрограмма завершена.\n");

    return 0;
}
