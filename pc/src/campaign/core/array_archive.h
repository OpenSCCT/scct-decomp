// array_archive.h -- how an archive stores a dynamic array
#ifndef CAMPAIGN_CORE_ARRAY_ARCHIVE_H
#define CAMPAIGN_CORE_ARRAY_ARCHIVE_H

#include "archive.h"
#include "containers.h"

// Whether the elements of an array lie in the file as they lie in memory. The name is invented.
template<class T> struct TPlainElement { enum { Value = 0 }; };
template<> struct TPlainElement<_WORD> { enum { Value = 1 }; };     // 0x68a30
template<> struct TPlainElement<INT> { enum { Value = 1 }; };       // 0x811a0
template<> struct TPlainElement<FVector> { enum { Value = 1 }; };   // 0x69150

// The number of elements in one to five bytes and then the elements.
template<class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array)
{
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

// An array without spare room.
template<class T> FArchive &operator<<(FArchive &Ar, TSArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayNum * sizeof(T));
    if (TPlainElement<T>::Value) {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        if (Ar.IsLoading())
            Array.Realloc(sizeof(T));
        Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(T));
    } else if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(0);
        Array.Add(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << Array(i);
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

// An array without spare room, whose bytes are stored in one piece.
inline FArchive &operator<<(FArchive &Ar, TSArray<BYTE> &Array)
{
    Ar.CountBytes(Array.ArrayNum, Array.ArrayNum);
    Ar << *(FCompactIndex *)&Array.ArrayNum;
    if (Ar.IsLoading())
        Array.Realloc(sizeof(BYTE));
    Ar.Serialize(Array.Data, Array.ArrayNum);
    return Ar;
}

// An array with an owner is left alone while the editor keeps its changes.
template<class T> inline FArchive &operator<<(FArchive &Ar, TTransArray<T> &Array)
{
    if (!Ar.IsTrans())
        Ar << (TArray<T> &)Array;
    return Ar;
}

#endif // CAMPAIGN_CORE_ARRAY_ARCHIVE_H
