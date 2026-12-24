// quick_sort.h -- sorts an array of any type in place
//
// The type needs a function Compare(A, B) that returns a number above, below or equal to 0. The name of Sort is that
// of Versus.
#ifndef CAMPAIGN_CORE_QUICK_SORT_H
#define CAMPAIGN_CORE_QUICK_SORT_H

#include "../math/core_math.h"

// Part of the array that is still to be sorted, both ends included.
template<class T> struct TSortRange {
    T *Min;
    T *Max;
};

// Sorts Num elements: quicksort with a stack of its own, and a selection sort for short ranges.
template<class T> void Sort(T *First, INT Num)
{
    if (Num < 2)
        return;
    TSortRange<T> Stack[32] = {{First, First + Num - 1}};
    for (TSortRange<T> *Top = Stack; Top >= Stack; Top--) {
        TSortRange<T> Current = *Top;
Again:
        INT Count = Current.Max - Current.Min + 1;
        if (Count <= 8) {
            while (Current.Max > Current.Min) {
                T *Last = Current.Min;
                for (T *Item = Current.Min + 1; Item <= Current.Max; Item++) {
                    if (Compare(*Item, *Last) > 0)
                        Last = Item;
                }
                Exchange(*Last, *Current.Max--);
            }
        } else {
            Exchange(Current.Min[Count / 2], Current.Min[0]);
            TSortRange<T> Inner = {Current.Min, Current.Max + 1};
            for (;;) {
                while (++Inner.Min <= Current.Max && Compare(*Inner.Min, *Current.Min) <= 0) {
                }
                while (--Inner.Max > Current.Min && Compare(*Inner.Max, *Current.Min) >= 0) {
                }
                if (Inner.Min > Inner.Max)
                    break;
                Exchange(*Inner.Min, *Inner.Max);
            }
            Exchange(*Current.Min, *Inner.Max);
            if (Inner.Max - 1 - Current.Min >= Current.Max - Inner.Min) {
                if (Current.Min + 1 < Inner.Max) {
                    Top->Min = Current.Min;
                    Top->Max = Inner.Max - 1;
                    Top++;
                }
                if (Current.Max > Inner.Min) {
                    Current.Min = Inner.Min;
                    goto Again;
                }
            } else {
                if (Current.Max > Inner.Min) {
                    Top->Min = Inner.Min;
                    Top->Max = Current.Max;
                    Top++;
                }
                if (Current.Min + 1 < Inner.Max) {
                    Current.Max = Inner.Max - 1;
                    goto Again;
                }
            }
        }
    }
}

#endif // CAMPAIGN_CORE_QUICK_SORT_H
