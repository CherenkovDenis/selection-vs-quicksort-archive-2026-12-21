#include "quick_sort.hpp"
#include "selection_sort.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;

namespace {
using Clock = chrono::steady_clock;
using SortFunction = void (*)(vector<int>&);

int compareInts(const void* left, const void* right) {
    int first;
    int second;
    memcpy(&first, left, sizeof(first));
    memcpy(&second, right, sizeof(second));
    return (first > second) - (first < second);
}

void cQsort(vector<int>& values) {
    qsort(values.data(), values.size(), sizeof(int), compareInts);
}

template <typename Sort>
double measureMicroseconds(const vector<int>& input, Sort sort) {
    vector<int> values = input;
    const auto start = Clock::now();
    sort(values);
    const auto finish = Clock::now();
    return chrono::duration<double, micro>(finish - start).count();
}

double average(const vector<double>& measurements) {
    return accumulate(measurements.begin(), measurements.end(), 0.0)
        / measurements.size();
}

vector<int> makeRandomArray(int size, mt19937& generator) {
    uniform_int_distribution<int> value(-1'000'000, 1'000'000);
    vector<int> values(size);
    for (int& item : values) {
        item = value(generator);
    }
    return values;
}

void benchmarkSize(int size, int sampleCount, mt19937& generator) {
    vector<double> selectionTimes;
    vector<double> quickSortTimes;
    vector<double> qsortTimes;
    selectionTimes.reserve(sampleCount);
    quickSortTimes.reserve(sampleCount);
    qsortTimes.reserve(sampleCount);

    for (int sample = 0; sample < sampleCount; sample++) {
        const vector<int> input = makeRandomArray(size, generator);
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

    cout << size << ';'
              << average(selectionTimes) << ';'
              << average(quickSortTimes) << ';'
              << average(qsortTimes) << ';'
              << sampleCount << '\n';
}
}

int main() {
    constexpr int sampleCount = 100;
    constexpr int sizes[]{10, 20, 50, 100, 200, 500, 1'000, 2'000, 5'000, 10'000};
    mt19937 generator(20261217);

    cout << fixed << setprecision(3);
    cout << "size;selection_us;quicksort_us;qsort_us;samples\n";
    for (int size : sizes) {
        benchmarkSize(size, sampleCount, generator);
    }
}
