
#include <iostream>
#include <cstdint>
#include <array>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>

// Количество повторений измерения.
const int RUNS = 10;

// Количество операций удвоения за один запуск.
const int REPETITIONS = 5000;

// Удвоение 4096-битного числа.
template <typename T, size_t N>
void double_number(std::array<T, N>& number)
{
    const unsigned int bits = sizeof(T) * 8;
    T carry = 0;

    for (size_t i = 0; i < N; ++i)
    {
        // Получаем старший бит текущего блока.
        T next_carry = static_cast<T>(
            number[i] >> (bits - 1)
        );

        // Сдвигаем блок влево и добавляем перенос.
        number[i] = static_cast<T>(
            (number[i] << 1) | carry
        );

        carry = next_carry;
    }
}

// Результат одного измерения.
struct Measurement
{
    long long time;
    uint64_t checksum;
};

// Выполнение одного измерения.
template <typename T, size_t N>
Measurement run_once()
{
    // Создаём 5000 отдельных 4096-битных чисел.
    std::vector<std::array<T, N>> numbers(REPETITIONS);

    // Заполняем все числа до начала измерения.
    for (int j = 0; j < REPETITIONS; ++j)
    {
        for (size_t i = 0; i < N; ++i)
        {
            numbers[j][i] = static_cast<T>(
                0x5555555555555555ULL
            );
        }
    }

    // Начинаем измерение.
    auto start = std::chrono::steady_clock::now();

    // Каждое число удваивается один раз.
    for (int j = 0; j < REPETITIONS; ++j)
    {
        double_number(numbers[j]);
    }

    // Завершаем измерение.
    auto finish = std::chrono::steady_clock::now();

    auto elapsed =
        std::chrono::duration_cast<std::chrono::microseconds>(
            finish - start
        );

    // Вычисляем контрольное значение после измерения.
    uint64_t checksum = 0;

    for (int j = 0; j < REPETITIONS; ++j)
    {
        for (size_t i = 0; i < N; ++i)
        {
            checksum = checksum * 31 + numbers[j][i];
        }
    }

    return {elapsed.count(), checksum};
}

// Проведение десяти измерений и расчёт статистики.
template <typename T, size_t N>
void benchmark_type(const char* type_name)
{
    std::vector<long long> times;
    uint64_t checksum = 0;

    std::cout << "\nТип блока: " << type_name << "\n";
    std::cout << "Количество блоков: " << N << "\n";

    for (int i = 0; i < RUNS; ++i)
    {
        Measurement result = run_once<T, N>();

        times.push_back(result.time);

        // Суммируем контрольные значения всех запусков.
        checksum += result.checksum;

        std::cout << "Запуск " << i + 1
                  << ": " << result.time << " мкс\n";
    }

    // Сортируем результаты для поиска статистики.
    std::sort(times.begin(), times.end());

    long long minimum = times.front();
    long long maximum = times.back();

    double sum = 0;

    for (long long time : times)
    {
        sum += time;
    }

    double average = sum / RUNS;

    double median =
        (times[RUNS / 2 - 1] + times[RUNS / 2]) / 2.0;

    std::cout << "Минимум: " << minimum << " мкс\n";
    std::cout << "Максимум: " << maximum << " мкс\n";
    std::cout << "Среднее: " << average << " мкс\n";
    std::cout << "Медиана: " << median << " мкс\n";

    std::cout << "Контрольное значение: " << checksum << "\n";
}

int main()
{
    std::cout << "=== Раздел 12. Измерение производительности ===\n";

    std::cout << "Размер числа: 4096 бит\n";
    std::cout << "Количество измерений: " << RUNS << "\n";
    std::cout << "Операций удвоения за измерение: "
              << REPETITIONS << "\n";

#ifdef __clang__
    std::cout << "Компилятор: Clang "
              << __clang_version__ << "\n";
#elif defined(__GNUC__)
    std::cout << "Компилятор: GCC "
              << __VERSION__ << "\n";
#endif

#ifdef __APPLE__
    std::cout << "Операционная система: macOS\n";
#elif defined(__linux__)
    std::cout << "Операционная система: Linux\n";
#endif

    std::cout << "\n=== Сравнение типов блоков ===\n";

    // 4096 бит: 256 блоков по 16 бит.
    benchmark_type<uint16_t, 256>("uint16_t");

    // 4096 бит: 128 блоков по 32 бита.
    benchmark_type<uint32_t, 128>("uint32_t");

    // 4096 бит: 64 блока по 64 бита.
    benchmark_type<uint64_t, 64>("uint64_t");

    std::cout << "\nИзмерения завершены.\n";

    return 0;
}
