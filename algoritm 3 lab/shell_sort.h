#pragma once

#include <vector>
#include <string>
#include <cstddef>
#include <chrono>

// 1. Сортировка Шелла
using GapFunc = std::size_t(*)(std::size_t n, std::size_t k);

// Три варианта выбора промежутков
std::size_t gapShellOriginal(std::size_t n, std::size_t k);   // n/2, n/4, ... (Шелл, 1959)
std::size_t gapKnuth(std::size_t n, std::size_t k);           // (3^k - 1)/2 : 1, 4, 13, 40, ...
std::size_t gapHibbard(std::size_t n, std::size_t k);         // 2^k - 1 : 1, 3, 7, 15, ...

// Сортировка Шелла с заданной функцией выбора промежутков
void shellSort(std::vector<int>& a, GapFunc gapFunc);

// Проверка массива на упорядоченность (неубывание)
bool isSorted(const std::vector<int>& a);

// 2. Работа с массивами
std::vector<int> generateRandomArray(std::size_t n, int lo, int hi,
    unsigned long long seed = 42);

// Сохранение/загрузка массива в бинарный файл
bool saveArrayToFile(const std::vector<int>& a, const std::string& filename);
bool loadArrayFromFile(std::vector<int>& a, const std::string& filename);

// 3. Таймер
class Timer {
public:
    void start();
    double stopMs(); // время в миллисекундах
private:
    std::chrono::high_resolution_clock::time_point begin_;
};