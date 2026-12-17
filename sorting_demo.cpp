#include "quick_sort.hpp"
#include "selection_sort.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

int compareInts(const void* left, const void* right) {
    const int first = *static_cast<const int*>(left);
    const int second = *static_cast<const int*>(right);
    return (first > second) - (first < second);
}

int main() {
    const std::vector<int> input{29, 10, 14, 37, 13, 10};

    std::vector<int> bySelection = input;
    std::vector<int> byQuickSort = input;
    std::vector<int> byQsort = input;

    selectionSort(bySelection);
    quickSort(byQuickSort);
    std::qsort(byQsort.data(), byQsort.size(), sizeof(int), compareInts);

    const auto print = [](const char* name, const std::vector<int>& values) {
        std::cout << name << ": ";
        for (int value : values) {
            std::cout << value << ' ';
        }
        std::cout << '\n';
    };

    print("Исходный массив", input);
    print("Selection Sort", bySelection);
    print("QuickSort", byQuickSort);
    print("qsort()", byQsort);
}
