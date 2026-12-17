#pragma once

#include <vector>
using namespace std;
inline void selectionSort(vector<int>& values) {
    const int size = values.size();

    for (int i = 0; i + 1 < size; i++) {
        int minIndex = i;

        for (int j = i + 1; j < size; j++) {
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
