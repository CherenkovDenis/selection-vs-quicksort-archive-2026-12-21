#pragma once

#include <cstddef>
#include <vector>
using namespace std;
inline void selectionSort(vector<int>& values) {
    const size_t size = values.size();

    for (size_t i = 0; i + 1 < size; i++) {
        size_t minIndex = i;

        for (size_t j = i + 1; j < size; j++) {
            if (values[j] < values[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            const int temporary = values[i];
            values[i] = values[minIndex];
            values[minIndex] = temporary;
        }
    }
}
