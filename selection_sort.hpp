#pragma once

#include <cstddef>
#include <vector>

// Сортировка выбором: на каждом проходе находит минимум
// в неотсортированной части и ставит его на очередную позицию.
// Время: O(n^2) в любом случае. Дополнительная память: O(1).
inline void selectionSort(std::vector<int>& values) {
    const std::size_t size = values.size();

    for (std::size_t i = 0; i + 1 < size; ++i) {
        std::size_t minIndex = i;

        for (std::size_t j = i + 1; j < size; ++j) {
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
