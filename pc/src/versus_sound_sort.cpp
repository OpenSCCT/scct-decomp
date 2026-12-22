// versus_sound_sort.cpp -- sorting the sounds that compete for a source, loudest first
#include "versus_build.h"
#include "unreal_types.h"

// One sound that asks for a source: 0x10 bytes. The caller is the subsystem's update.
struct FSoundRequest {
    INT   unk_0;
    FLOAT Priority;                     // +0x4
    INT   unk_8;
    INT   unk_c;
};

// Below zero when A comes before B.
inline FLOAT Compare(const FSoundRequest &A, const FSoundRequest &B)
{
    return B.Priority - A.Priority;
}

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
                    if (Compare(*Item, *Last) >= 0.f)
                        Last = Item;
                }
                Exchange(*Last, *Current.Max--);
            }
        } else {
            Exchange(Current.Min[Count / 2], Current.Min[0]);
            TSortRange<T> Inner = {Current.Min, Current.Max + 1};
            for (;;) {
                while (++Inner.Min <= Current.Max && !(Compare(*Inner.Min, *Current.Min) >= 0.f)) {
                }
                while (--Inner.Max > Current.Min && Compare(*Inner.Max, *Current.Min) >= 0.f) {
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

// Scaffolding for the link, not part of the unit.
void Escape(void *Object);
void Driver_Sort(FSoundRequest *Requests, INT Count)
{
    Sort(Requests, Count);
    Escape(Requests);
    Sort(Requests, Count);
}
