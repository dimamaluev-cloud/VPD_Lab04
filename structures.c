
#include <stdio.h>

// 6.1. Предварительное объявление структуры
struct ForwardPerson;

// 6.1. Обычная именованная структура
struct Person {
    char name[64];
    int age;
};

// 6.1. Определение структуры и одновременное объявление переменной
struct PersonWithVariable {
    char name[64];
    int age;
} person1;

// 6.1. Анонимная структура с переменной
struct {
    char name[64];
    int age;
} person2;

// 6.1. Анонимная структура с псевдонимом типа через typedef
typedef struct {
    char name[64];
    int age;
} PersonAlias;

// 6.1. Именованная структура и псевдоним типа через typedef
typedef struct PersonNamed {
    char name[64];
    int age;
} PersonNamed;

// 6.2. Инициализация структуры
void structure_initialization(void)
{
    printf("\n6.2. Инициализация структуры\n");

    // Инициализация по порядку полей
    struct Person a = {"Том", 38};

    // Инициализация по именам полей
    struct Person b = {
        .name = "Боб",
        .age = 41
    };

    printf("Первый человек: %s, возраст: %d\n", a.name, a.age);
    printf("Второй человек: %s, возраст: %d\n", b.name, b.age);
}

// 6.3. Операторы . и ->
void structure_operators(void)
{
    printf("\n6.3. Операторы . и ->\n");

    // Создаём структуру и указатель на неё
    struct Person tom = {"Том", 38};
    struct Person *p = &tom;

    // Обращение к полям через точку
    printf("Имя через точку: %s\n", tom.name);
    printf("Возраст через точку: %d\n", tom.age);

    // Обращение к полям через указатель
    printf("Имя через стрелку: %s\n", p->name);
    printf("Возраст через стрелку: %d\n", p->age);

    // Оба выражения обращаются к одному полю
    printf("Возраст через (*p).age: %d\n", (*p).age);
}

// 6.4. Заполнение и выравнивание структуры
void structure_alignment(void)
{
    printf("\n6.4. Заполнение и выравнивание структуры\n");

    // Структура с полями разных типов
    struct Example {
        char a;
        int b;
        char c;
    };

    // Сумма размеров отдельных полей
    size_t fields_size =
        sizeof(char) + sizeof(int) + sizeof(char);

    // Полный размер структуры
    size_t structure_size = sizeof(struct Example);

    printf("Размер поля char: %zu байт\n", sizeof(char));
    printf("Размер поля int: %zu байт\n", sizeof(int));
    printf("Сумма размеров полей: %zu байт\n", fields_size);
    printf("Размер всей структуры: %zu байт\n", structure_size);

    printf("Дополнительное заполнение: %zu байт\n",
           structure_size - fields_size);
}

int main(void)
{
    printf("Лабораторная работа № 4\n");
    printf("Часть IV. Структуры и пользовательские типы\n");

    // Показываем работу с разными формами структур
    struct Person person = {"Анна", 20};
    PersonAlias person_alias = {"Мария", 21};
    PersonNamed person_named = {"Иван", 22};

    printf("\n6.1. Способы определения структуры\n");
    printf("Именованная структура: %s, %d лет\n",
           person.name, person.age);
    printf("Структура с typedef: %s, %d лет\n",
           person_alias.name, person_alias.age);
    printf("Именованная структура с typedef: %s, %d лет\n",
           person_named.name, person_named.age);

    structure_initialization();
    structure_operators();
    structure_alignment();

    return 0;
}
