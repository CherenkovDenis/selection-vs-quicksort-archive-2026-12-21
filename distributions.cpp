#include "quick_sort.hpp"
#include "selection_sort.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {
using Clock = std::chrono::steady_clock;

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

std::vector<int> makeArray(int size, const std::string& type, std::mt19937& generator) {
    std::vector<int> values(size);
    if (type == "random") {
        std::uniform_int_distribution<int> value(-1'000'000, 1'000'000);
        for (int& item : values) {
            item = value(generator);
        }
    } else if (type == "ascending" || type == "nearly_sorted") {
        std::iota(values.begin(), values.end(), 0);
        if (type == "nearly_sorted") {
            std::uniform_int_distribution<int> index(0, size - 1);
            for (int i = 0; i < std::max(1, size / 100); ++i) {
                std::swap(values[index(generator)], values[index(generator)]);
            }
        }
    } else if (type == "descending") {
        std::iota(values.rbegin(), values.rend(), 0);
    } else {
        std::fill(values.begin(), values.end(), 42);
    }
    return values;
}

void benchmarkType(const std::string& type, std::mt19937& generator) {
    constexpr int size = 10'000;
    constexpr int sampleCount = 100;
    std::vector<double> selectionTimes;
    std::vector<double> quickSortTimes;
    std::vector<double> qsortTimes;
    selectionTimes.reserve(sampleCount);
    quickSortTimes.reserve(sampleCount);
    qsortTimes.reserve(sampleCount);

    for (int sample = 0; sample < sampleCount; ++sample) {
        const std::vector<int> input = makeArray(size, type, generator);
        selectionTimes.push_back(measureMicroseconds(input, selectionSort));
        quickSortTimes.push_back(measureMicroseconds(input, quickSort));
        qsortTimes.push_back(measureMicroseconds(input, cQsort));
    }

    std::cout << type << ';' << size << ';'
              << average(selectionTimes) << ';'
              << average(quickSortTimes) << ';'
              << average(qsortTimes) << ';'
              << sampleCount << '\n';
}
} // namespace

int main() {
    const std::vector<std::string> types{
        "random", "ascending", "descending", "nearly_sorted", "equal"
    };
    std::mt19937 generator(20261217);

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "type;size;selection_us;quicksort_us;qsort_us;samples\n";
    for (const std::string& type : types) {
        benchmarkType(type, generator);
    }
}
