// model_record_a4_array.cpp -- the serializer of a model's array of 0xa4-byte records
//
// The record is not identified; level/model_archives_archive_3.cpp serializes one and gives it the
// placeholder name used here.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/containers.h"

   // RVA 0x1ea40

template<class T> inline void *operator new(size_t Size, TArray<T> &Array)
{
    return &Array(Array.Add());
}

template<class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(Array) T;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

#include "model_elements.h"

// Scaffolding for the link, not part of the unit.
// The bodies of the functions at 0x1096f0 and 0x109e10, as far as their register use goes.
// FAKEMATCH: the original is TArray<T>::Empty, 0x1096f0, which destroys the elements
template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
// FUnnamedRecord_109e80::FUnnamedRecord_109e80
__declspec(noinline) FUnnamedRecord_109e80::FUnnamedRecord_109e80() {}
void Driver_Records(FArchive *Ar, TArray<FUnnamedRecord_109e80> *Records)
{
    *Ar << Records[0];
    *Ar << Records[1];
}
