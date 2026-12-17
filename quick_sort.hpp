#pragma once

#include <algorithm>
#include <utility>
#include <vector>
using namespace std;

inline int median3(int a, int b, int c) {
    if (a < b) return b < c ? b : max(a, c);
    return a < c ? a : max(b, c);
}

inline void quickSort(vector<int>& a, int low, int high) {
    while (low < high) {
        int mid = low + (high - low) / 2;
        int pivot = median3(a[low], a[mid], a[high]);
        int lt = low, i = low, gt = high;
        while (i <= gt) {
            if (a[i] < pivot) swap(a[lt++], a[i++]);
            else if (a[i] > pivot) swap(a[i], a[gt--]);
            else i++;
        }
        if (lt - low < high - gt) {
            quickSort(a, low, lt - 1); low = gt + 1;
        } else {
            quickSort(a, gt + 1, high); high = lt - 1;
        }
    }
}

inline void quickSort(vector<int>& values) {
    if (values.size() < 2) {
        return;
    }
    const int high = values.size() - 1;
    quickSort(values, 0, high);
}
