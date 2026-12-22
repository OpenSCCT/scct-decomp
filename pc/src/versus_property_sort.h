// versus_property_sort.h -- the quicksort the property windows order their lists with, and the walk
// over every object of a class
//
// The sort follows the one the unit versus_sound_sort.cpp recovered, with whole-number comparisons.
#ifndef VERSUS_PROPERTY_SORT_H
#define VERSUS_PROPERTY_SORT_H

#include "versus_property_items.h"

extern "C" __declspec(dllimport) INT __cdecl wcscmp(const TCHAR *A, const TCHAR *B);

template<class T> inline void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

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

inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }

// Orders classes by name.
inline INT Compare(UClass *A, UClass *B)
{
    return appStrcmp(A->GetName(), B->GetName());
}

// Orders items by caption.
INT Compare(FTreeItem *A, FTreeItem *B);

// Walks every live object of class T.
template <class T> class TObjectIterator {
public:
    TObjectIterator() : Objects(&UObject::GObjObjects), Index(-1) { First(); }
    // FAKEMATCH: the constructor calls operator++. The executable keeps that one call out of line
    // and expands the one in the loop, which this compiler does only for two functions.
    TObjectIterator &First();
    TObjectIterator &operator++()
    {
        while (++Index < Objects->Num()
            && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
            ;
        return *this;
    }
    operator UBOOL() { return Index < Objects->Num(); }
    T *operator*() { return static_cast<T *>((*Objects)(Index)); }
    T *operator->() { return static_cast<T *>((*Objects)(Index)); }

protected:
    TArray<UObject *> *Objects;
    INT Index;
};

#endif // VERSUS_PROPERTY_SORT_H
