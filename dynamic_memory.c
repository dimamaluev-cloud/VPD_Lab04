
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

    // malloc не инициализирует выделенную память
    printf("malloc(): память не инициализируется.\n");

    // calloc заполняет выделенную память нулевыми байтами
    printf("calloc(): память заполняется нулевыми байтами.\n");

    // Освобождаем память
    free(first);
    free(second);
}


// ==========================================
// 4.4. REALLOC() - РАСТУЩИЙ МАССИВ
// ==========================================

void realloc_example(void)
{
    // Количество элементов в массиве
    size_t size = 0;

    // Начальная вместимость массива
    size_t capacity = 4;

    // Выделяем память для четырёх элементов
    int *data = malloc(capacity * sizeof *data);

    if (data == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    // Добавляем в массив десять чисел
    for (int i = 0; i < 10; ++i)
    {
        // Проверяем, осталось ли место
        if (size == capacity)
        {
            // Увеличиваем вместимость в два раза
            size_t new_capacity = capacity * 2;

            // Изменяем размер выделенной памяти
            int *temp = realloc(
                data,
                new_capacity * sizeof *data
            );

            // Проверяем результат realloc
            if (temp == NULL)
            {
                printf("Ошибка изменения размера памяти!\n");
                free(data);
                return;
            }

            // Сохраняем новый адрес памяти
            data = temp;

            // Обновляем вместимость
            capacity = new_capacity;

            printf("Новая вместимость массива: %zu\n", capacity);
        }

        // Добавляем новое число
        data[size] = i * 10;

        // Увеличиваем количество элементов
        size++;
    }

    printf("\n4.4. Растущий массив\n");

    // Выводим элементы массива
    printf("Элементы массива: ");

    for (size_t i = 0; i < size; ++i)
    {
        printf("%d ", data[i]);
    }

    printf("\nКоличество элементов: %zu\n", size);
    printf("Вместимость массива: %zu\n", capacity);

    // Освобождаем память
    free(data);
}


// ==========================================
// 4.5. ТИПИЧНЫЕ ОШИБКИ ПАМЯТИ
// ==========================================

void memory_errors_example(void)
{
    printf("\n4.5. Типичные ошибки управления памятью\n");

    // Утечка памяти
    printf("\n1. Утечка памяти:\n");
    printf("Память выделена, но не освобождена функцией free().\n");

    // Висячий указатель
    printf("\n2. Висячий указатель:\n");
    printf("Указатель ссылается на уже освобождённую память.\n");

    // Использование после освобождения
    printf("\n3. Использование после освобождения:\n");
    printf("Обращение к памяти после вызова free().\n");

    // Повторное освобождение
    printf("\n4. Повторное освобождение:\n");
    printf("Повторный вызов free() для одного блока памяти.\n");

    // Выход за границы массива
    printf("\n5. Выход за границы массива:\n");
    printf("Обращение к элементу за пределами массива.\n");

    // Недопустимый указатель
    printf("\n6. Недопустимый указатель:\n");
    printf("Попытка использовать NULL или неправильный указатель.\n");

    // Ошибка при использовании realloc
    printf("\n7. Ошибка realloc:\n");
    printf("Потеря старого адреса, если realloc не смог выделить память.\n");

    // Здесь мы только объясняем ошибки,
    // но намеренно не выполняем опасные операции.
}


// ==========================================
// 4.6. GOTO CLEANUP
// ==========================================

int process(const char *name)
{
    int result = 1;

    // Пока файл не открыт
    FILE *file = NULL;

    // Пока память не выделена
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

    realloc_example();

    memory_errors_example();

    process("dynamic_memory.c");

    printf("\nПрограмма завершена.\n");

    return 0;
}
