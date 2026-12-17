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
#include <string>
#include <vector>
using namespace std;

namespace {
using Clock = chrono::steady_clock;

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

vector<int> makeArray(int size, const string& type, mt19937& generator) {
    vector<int> values(size);
    if (type == "random") {
        uniform_int_distribution<int> value(-1'000'000, 1'000'000);
        for (int& item : values) {
            item = value(generator);
        }
    } else if (type == "ascending" || type == "nearly_sorted") {
        iota(values.begin(), values.end(), 0);
        if (type == "nearly_sorted") {
            uniform_int_distribution<int> index(0, size - 1);
            for (int i = 0; i < max(1, size / 100); i++) {
                swap(values[index(generator)], values[index(generator)]);
            }
        }
    } else if (type == "descending") {
        iota(values.rbegin(), values.rend(), 0);
    } else {
        fill(values.begin(), values.end(), 42);
    }
    return values;
}

void benchmarkType(const string& type, mt19937& generator) {
    constexpr int size = 10'000;
    constexpr int sampleCount = 100;
    vector<double> selectionTimes;
    vector<double> quickSortTimes;
    vector<double> qsortTimes;
    selectionTimes.reserve(sampleCount);
    quickSortTimes.reserve(sampleCount);
    qsortTimes.reserve(sampleCount);

    for (int sample = 0; sample < sampleCount; sample++) {
        const vector<int> input = makeArray(size, type, generator);
        selectionTimes.push_back(measureMicroseconds(input, selectionSort));
        quickSortTimes.push_back(measureMicroseconds(input, quickSort));
        qsortTimes.push_back(measureMicroseconds(input, cQsort));
    }

    cout << type << ';' << size << ';'
              << average(selectionTimes) << ';'
              << average(quickSortTimes) << ';'
              << average(qsortTimes) << ';'
              << sampleCount << '\n';
}
}

int main() {
    const vector<string> types{
        "random", "ascending", "descending", "nearly_sorted", "equal"
    };
    mt19937 generator(20261217);

    cout << fixed << setprecision(3);
    cout << "type;size;selection_us;quicksort_us;qsort_us;samples\n";
    for (const string& type : types) {
        benchmarkType(type, generator);
    }
}
