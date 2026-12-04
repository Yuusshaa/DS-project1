#pragma once

#include "dynarray.h"

template <typename T, typename Less>
void mergeSortRange(Vec<T>& values, Vec<T>& buffer, int first, int last, Less less) {
    if (last - first < 2) {
        return;
    }
    int middle = first + (last - first) / 2;
    mergeSortRange(values, buffer, first, middle, less);
    mergeSortRange(values, buffer, middle, last, less);

    int left = first;
    int right = middle;
    int output = first;
    while (left < middle && right < last) {
        if (less(values[right], values[left])) {
            buffer[output++] = values[right++];
        } else {
            buffer[output++] = values[left++];
        }
    }
    while (left < middle) {
        buffer[output++] = values[left++];
    }
    while (right < last) {
        buffer[output++] = values[right++];
    }
    for (int i = first; i < last; ++i) {
        values[i] = buffer[i];
    }
}

template <typename T, typename Less>
void mergeSort(Vec<T>& values, Less less) {
    Vec<T> buffer;
    buffer.resize(values.size(), T());
    mergeSortRange(values, buffer, 0, values.size(), less);
}
