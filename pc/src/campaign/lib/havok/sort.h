// sort.h -- hkSort, the sorting of an array
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SORT_H
#define CAMPAIGN_LIB_HAVOK_SORT_H

#include "havok_base.h"

// Whether a value comes before another one.
template<class T> class hkLess {
public:
    hkBool operator()(const T& a, const T& b) const { return a < b; }
};

// Exchanges two values.
template<class T> __forceinline void hkSwap(T& a, T& b)
{
    T c = a;
    a = b;
    b = c;
}

// Sorts the elements from left to right, by parting them at the middle one.
template<class T, class LESS> void hkQuickSort(T* elements, int left, int right, LESS less)
{
    int j = right;
    int i = left;
    __declspec(align(16)) T middle = elements[(left + right) >> 1];
    do {
        while (less(elements[i], middle)) {
            i++;
        }
        while (less(middle, elements[j])) {
            j--;
        }
        if (j < i) {
            break;
        }
        if (j != i) {
            T element = elements[j];
            elements[j] = elements[i];
            elements[i] = element;
        }
        j--;
        i++;
    } while (i <= j);
    if (left < j) {
        hkQuickSort(elements, left, j, less);
    }
    if (i < right) {
        hkQuickSort(elements, i, right, less);
    }
}

// Sorts numElements elements.
template<class T, class LESS> inline void hkSort(T* elements, int numElements, LESS less)
{
    if (numElements > 1) {
        hkQuickSort(elements, 0, numElements - 1, less);
    }
}
template<class T> inline void hkSort(T* elements, int numElements)
{
    hkSort(elements, numElements, hkLess<T>());
}

// Lets an element of a heap sink to its place. The elements count from 1 here.
template<class T, class LESS> void hkSiftDown(T* elements, int index, int numElements, LESS less)
{
    T element = elements[index - 1];
    while (index <= numElements / 2) {
        int child = index + index;
        if (child < numElements && less(elements[child - 1], elements[child])) {
            ++child;
        }
        if (!less(element, elements[child - 1])) {
            break;
        }
        elements[index - 1] = elements[child - 1];
        index = child;
    }
    elements[index - 1] = element;
}

// Sorts by building a heap and taking its greatest element away until nothing is left.
template<class T, class LESS> void hkHeapSort(T* elements, int numElements, LESS less)
{
    for (int i = numElements / 2; i > 0; --i) {
        hkSiftDown(elements, i, numElements, less);
    }
    while (numElements >= 1) {
        hkSwap(elements[0], elements[numElements - 1]);
        --numElements;
        hkSiftDown(elements, 1, numElements, less);
    }
}

#endif // CAMPAIGN_LIB_HAVOK_SORT_H
