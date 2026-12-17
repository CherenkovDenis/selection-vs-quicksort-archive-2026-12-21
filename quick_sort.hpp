#pragma once

#include <utility>
#include <vector>

using namespace std;

inline int medianOfThree(vector<int>& a, int low, int high) {
    int mid = low + (high - low) / 2;

    if (a[mid] < a[low]) {
        swap(a[low], a[mid]);
    }
    if (a[high] < a[low]) {
        swap(a[low], a[high]);
    }
    if (a[mid] < a[high]) {
        swap(a[mid], a[high]);
    }

    return a[high];
}

inline int partition(vector<int>& a, int low, int high) {
    int pivot = medianOfThree(a, low, high);
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (a[j] <= pivot) {
            ++i;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

inline void quickSort(vector<int>& a, int low, int high) {
    if (low < high) {
        int pivotIndex = partition(a, low, high);

        quickSort(a, low, pivotIndex - 1);
        quickSort(a, pivotIndex + 1, high);
    }
}

inline void quickSort(vector<int>& values) {
    if (values.size() < 2) {
        return;
    }
    const int high = values.size() - 1;
    quickSort(values, 0, high);
}
