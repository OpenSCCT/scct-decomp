// array_archive_checked.h -- core/array_archive.h with the assertions that some files saw
// VIEW: part of core/array_archive.h, to be joined with it. The assertions leave no code. They decide that the helpers
// of the loading branch stay calls where the elements are read one by one.
#ifndef CAMPAIGN_CORE_ARRAY_ARCHIVE_H
#define CAMPAIGN_CORE_ARRAY_ARCHIVE_H

#include "archive.h"
#include "compiled_out_check.h"
#include "containers.h"

// Whether the elements of an array lie in the file as they lie in memory. The name is invented.
template<class T> struct TPlainElement { enum { Value = 0 }; };
template<> struct TPlainElement<_WORD> { enum { Value = 1 }; };     // 0x68a30
template<> struct TPlainElement<INT> { enum { Value = 1 }; };       // 0x811a0
template<> struct TPlainElement<FVector> { enum { Value = 1 }; };   // 0x69150

// The number of elements in one to five bytes and then the elements.
template<class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array)
{
    check(Array.ArrayMax >= Array.ArrayNum);
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
    if (TPlainElement<T>::Value) {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        if (Ar.IsLoading()) {
            Array.ArrayMax = Array.ArrayNum;
            Array.Realloc(sizeof(T));
        }
        Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(T));
    } else if (Ar.IsLoading()) {
        INT NewNum;
        check(!Ar.IsSaving());
        check(Array.ArrayNum >= 0);
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new (Array) T;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

#endif // CAMPAIGN_CORE_ARRAY_ARCHIVE_H
