#include "quick_sort.hpp"
#include "selection_sort.hpp"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <vector>
using namespace std;

int compareInts(const void* left, const void* right) {
    int first;
    int second;
    memcpy(&first, left, sizeof(first));
    memcpy(&second, right, sizeof(second));
    return (first > second) - (first < second);
}

int main() {
    const vector<int> input{29, 10, 14, 37, 13, 10};

    vector<int> bySelection = input;
    vector<int> byQuickSort = input;
    vector<int> byQsort = input;

    selectionSort(bySelection);
    quickSort(byQuickSort);
    qsort(byQsort.data(), byQsort.size(), sizeof(int), compareInts);

    const auto print = [](const char* name, const vector<int>& values) {
        cout << name << ": ";
        for (int value : values) {
            cout << value << ' ';
        }
        cout << '\n';
    };

    print("Исходный массив", input);
    print("Selection Sort", bySelection);
    print("QuickSort", byQuickSort);
    print("qsort()", byQsort);
}
