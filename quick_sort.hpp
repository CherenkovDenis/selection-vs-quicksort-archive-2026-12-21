#pragma once

#include <algorithm>
#include <vector>
using namespace std;

namespace quick_sort_detail {

inline int medianOfThree(int first, int middle, int last) {
    if (first < middle) {
        return middle < last ? middle : max(first, last);
    }
    return first < last ? first : max(middle, last);
}

inline void sortRange(vector<int>& values, int low, int high) {
    while (low < high) {
        const int middle = low + (high - low) / 2;
        const int pivot = medianOfThree(values[low], values[middle], values[high]);
        int lessEnd = low;
        int current = low;
        int greaterStart = high;

        while (current <= greaterStart) {
            if (values[current] < pivot) {
                swap(values[lessEnd], values[current]);
                lessEnd++;
                current++;
            } else if (values[current] > pivot) {
                swap(values[current], values[greaterStart]);
                greaterStart--;
            } else {
                current++;
            }
        }
        if (lessEnd - low < high - greaterStart) {
            sortRange(values, low, lessEnd - 1);
            low = greaterStart + 1;
        } else {
            sortRange(values, greaterStart + 1, high);
            high = lessEnd - 1;
        }
    }
}

}
inline void quickSort(vector<int>& values) {
    if (values.size() < 2) {
        return;
    }
    const int high = values.size() - 1;
    quick_sort_detail::sortRange(values, 0, high);
}
