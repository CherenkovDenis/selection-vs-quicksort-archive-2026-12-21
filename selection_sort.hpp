#pragma once

#include <algorithm>
#include <vector>
using namespace std;
inline void selectionSort(vector<int>& values) {
    int n = values.size();

    for (int i = 0; i + 1 < n; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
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
