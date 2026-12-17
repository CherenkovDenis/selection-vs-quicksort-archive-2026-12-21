#include "quick_sort.hpp"
#include "selection_sort.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

namespace {
using Clock = std::chrono::steady_clock;
using SortFunction = void (*)(std::vector<int>&);

int compareInts(const void* left, const void* right) {
    const int first = *static_cast<const int*>(left);
    const int second = *static_cast<const int*>(right);
    return (first > second) - (first < second);
}

void cQsort(std::vector<int>& values) {
    std::qsort(values.data(), values.size(), sizeof(int), compareInts);
}

template <typename Sort>
double measureMicroseconds(const std::vector<int>& input, Sort sort) {
    // Копия создаётся до запуска таймера, поэтому в результат входит только сортировка.
    std::vector<int> values = input;
    const auto start = Clock::now();
    sort(values);
    const auto finish = Clock::now();
    return std::chrono::duration<double, std::micro>(finish - start).count();
}

double average(const std::vector<double>& measurements) {
    return std::accumulate(measurements.begin(), measurements.end(), 0.0)
        / measurements.size();
}

std::vector<int> makeRandomArray(int size, std::mt19937& generator) {
    std::uniform_int_distribution<int> value(-1'000'000, 1'000'000);
    std::vector<int> values(size);
    for (int& item : values) {
        item = value(generator);
    }
    return values;
}

void benchmarkSize(int size, int sampleCount, std::mt19937& generator) {
    std::vector<double> selectionTimes;
    std::vector<double> quickSortTimes;
    std::vector<double> qsortTimes;
    selectionTimes.reserve(sampleCount);
    quickSortTimes.reserve(sampleCount);
    qsortTimes.reserve(sampleCount);

    for (int sample = 0; sample < sampleCount; ++sample) {
        const std::vector<int> input = makeRandomArray(size, generator);

        // Чередуем порядок алгоритмов, чтобы уменьшить влияние постоянного порядка запуска.
        if (sample % 3 == 0) {
            selectionTimes.push_back(measureMicroseconds(input, selectionSort));
            quickSortTimes.push_back(measureMicroseconds(input, quickSort));
            qsortTimes.push_back(measureMicroseconds(input, cQsort));
        } else if (sample % 3 == 1) {
            quickSortTimes.push_back(measureMicroseconds(input, quickSort));
            qsortTimes.push_back(measureMicroseconds(input, cQsort));
            selectionTimes.push_back(measureMicroseconds(input, selectionSort));
        } else {
            qsortTimes.push_back(measureMicroseconds(input, cQsort));
            selectionTimes.push_back(measureMicroseconds(input, selectionSort));
            quickSortTimes.push_back(measureMicroseconds(input, quickSort));
        }
    }

    std::cout << size << ';'
              << average(selectionTimes) << ';'
              << average(quickSortTimes) << ';'
              << average(qsortTimes) << ';'
              << sampleCount << '\n';
}
} // namespace

int main() {
    constexpr int sampleCount = 100;
    constexpr int sizes[]{10, 20, 50, 100, 200, 500, 1'000, 2'000, 5'000, 10'000};
    std::mt19937 generator(20261217);

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "size;selection_us;quicksort_us;qsort_us;samples\n";
    for (int size : sizes) {
        benchmarkSize(size, sampleCount, generator);
    }
}
