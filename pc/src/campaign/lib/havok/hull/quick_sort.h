// quick_sort.h -- the sort of the library
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_QUICK_SORT_H
#define CAMPAIGN_LIB_HAVOK_QUICK_SORT_H

#include "../havok_base.h"

// The order of a type's own operator<.
template<class T> struct hkLess {
    hkBool operator()(const T& a, const T& b) const { return a < b; }
};

// Sorts the elements first to last. The element in the middle divides them.
template<class T, class LESS> void hkQuickSortRange(T* data, int first, int last, LESS less)
{
    for (;;) {
        int j = last;
        int i = first;
        __declspec(align(16)) T middle = data[(first + last) >> 1];
        do {
            while (less(data[i], middle)) {
                ++i;
            }
            while (less(middle, data[j])) {
                --j;
            }
            if (j < i) {
                break;
            }
            if (j != i) {
                __declspec(align(16)) T other = data[j];
                data[j] = data[i];
                data[i] = other;
            }
            --j;
            ++i;
        } while (i <= j);
        if (first < j) {
            hkQuickSortRange(data, first, j, less);
        }
        if (i >= last) {
            return;
        }
        first = i;
    }
}

// Sorts numElements elements.
template<class T, class LESS> void hkQuickSort(T* data, int numElements, LESS less)
{
    if (numElements > 1) {
        hkQuickSortRange(data, 0, numElements - 1, less);
    }
}
template<class T> void hkQuickSort(T* data, int numElements)
{
    hkQuickSort(data, numElements, hkLess<T>());
}

#endif // CAMPAIGN_LIB_HAVOK_QUICK_SORT_H
