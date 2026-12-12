
#include <stdio.h>

int main(void)
{
    // ==========================================
    // 1. УКАЗАТЕЛИ И АДРЕСА
    // ==========================================

    printf("========== POINTERS AND ADDRESSES ==========\n");

    int number = 304;

    // Создаём указатель на переменную number
    int *ptr = &number;

    printf("Value: %d\n", number);
    printf("Address of number: %p\n", (void *)&number);
    printf("Pointer value: %p\n", (void *)ptr);
    printf("Value through pointer: %d\n", *ptr);

    // Изменяем значение через указатель
    *ptr = 500;

    printf("\nAfter changing value:\n");
    printf("Number: %d\n", number);
    printf("Pointer: %d\n", *ptr);
    printf("Address of pointer: %p\n", (void *)&ptr);


    // ==========================================
    // 2. РАЗМЕРЫ ТИПОВ И УКАЗАТЕЛЕЙ
    // ==========================================

    printf("\n========== SIZES IN BYTES ==========\n");

    int *int_ptr = NULL;
    char *char_ptr = NULL;
    double *double_ptr = NULL;

    printf("Size of int: %zu\n", sizeof(int));
    printf("Size of int pointer: %zu\n", sizeof(int_ptr));
    printf("Size of char pointer: %zu\n", sizeof(char_ptr));
    printf("Size of double pointer: %zu\n", sizeof(double_ptr));


    // ==========================================
    // 3. МАССИВЫ И УКАЗАТЕЛИ
    // ==========================================

    printf("\n========== ARRAYS AND POINTERS ==========\n");

    int numbers[] = {10, 20, 30, 40, 50};

    // Указатель на первый элемент массива
    int *array_ptr = numbers;

    for (int i = 0; i < 5; i++)
    {
        printf("numbers[%d] = %d\n", i, numbers[i]);
        printf("*(array_ptr + %d) = %d\n", i, *(array_ptr + i));
    }


    // ==========================================
    // 4. АДРЕСА ЭЛЕМЕНТОВ МАССИВА
    // ==========================================

    printf("\n========== ARRAY ADDRESSES ==========\n");

    printf("Address of numbers[0]: %p\n",
           (void *)&numbers[0]);

    printf("Address of numbers[1]: %p\n",
           (void *)&numbers[1]);

    printf("Address of numbers[2]: %p\n",
           (void *)&numbers[2]);

    printf("Element size: %zu bytes\n",
           sizeof(numbers[0]));


    // ==========================================
    // 5. СРАВНЕНИЕ СПОСОБОВ ДОСТУПА К ЭЛЕМЕНТУ
    // ==========================================

    printf("\n========== POINTER ARITHMETIC ==========\n");

    int index = 2;

    printf("Using array index: %d\n", numbers[index]);

    printf("Using pointer: %d\n", *(array_ptr + index));

    printf("Both expressions access the same element.\n");


    // ==========================================
    // ЗАВЕРШЕНИЕ ПРОГРАММЫ
    // ==========================================

    printf("\n========== PROGRAM FINISHED ==========\n");

    return 0;
}
