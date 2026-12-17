#pragma once

#include <algorithm>
#include <vector>

namespace quick_sort_detail {

inline int medianOfThree(int first, int middle, int last) {
    if (first < middle) {
        return middle < last ? middle : std::max(first, last);
    }
    return first < last ? first : std::max(middle, last);
}

inline void sortRange(std::vector<int>& values, int low, int high) {
    while (low < high) {
        const int middle = low + (high - low) / 2;
        const int pivot = medianOfThree(values[low], values[middle], values[high]);

        // После разбиения: [меньше pivot] [равно pivot] [больше pivot].
        int lessEnd = low;
        int current = low;
        int greaterStart = high;

        while (current <= greaterStart) {
            if (values[current] < pivot) {
                std::swap(values[lessEnd], values[current]);
                ++lessEnd;
                ++current;
            } else if (values[current] > pivot) {
                std::swap(values[current], values[greaterStart]);
                --greaterStart;
            } else {
                ++current;
            }
        }

        // Рекурсивно сортируется меньшая часть, чтобы ограничить глубину стека.
        if (lessEnd - low < high - greaterStart) {
            sortRange(values, low, lessEnd - 1);
            low = greaterStart + 1;
        } else {
            sortRange(values, greaterStart + 1, high);
            high = lessEnd - 1;
        }
    }
}

} // namespace quick_sort_detail

// Быстрая сортировка с медианой трёх и трёхчастным разбиением.
// Среднее время: O(n log n), худшее: O(n^2).
inline void quickSort(std::vector<int>& values) {
    if (values.size() < 2) {
        return;
    }
    quick_sort_detail::sortRange(values, 0, static_cast<int>(values.size()) - 1);
}
