// font_class.h -- how a font is loaded, with the records of old packages
#ifndef VERSUS_CANVAS_FONT_CLASS_H
#define VERSUS_CANVAS_FONT_CLASS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_count.h"
#include "font.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }
inline void *operator new[](unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &((T *)Array.Data)[Index];
}

template<class T> inline FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new (A) T;
    } else {
        Ar << *(FCompactIndex *)&A.ArrayNum;
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

template <class T> inline INT TArray<T>::AddItem(const T &Item)
{
    INT Index = FArray::Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}

template <class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template <class T> inline void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template <class T> __declspec(noinline) TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

inline FArchive &operator<<(FArchive &Ar, UMaterial *&Material) { return Ar << *(UObject **)&Material; }

// Where one character lies on its page, as old packages store it.
struct FOldFontCharacter {
    INT StartU, StartV;
    INT USize, VSize;

    friend FArchive &operator<<(FArchive &Ar, FOldFontCharacter &C)
    {
        return Ar << C.StartU << C.StartV << C.USize << C.VSize;
    }
};

// One page of an old package's font: 16 bytes.
struct FOldFontPage {
    UMaterial *Texture;
    TArray<FOldFontCharacter> Characters;

    __declspec(noinline) FOldFontPage() {}
    __declspec(noinline) ~FOldFontPage() {}

    friend FArchive &operator<<(FArchive &Ar, FOldFontPage &P)
    {
        return Ar << P.Texture << P.Characters;
    }
};

// 0x110940 and 0x110ba0: retail keeps these two out of line.
template <> __declspec(noinline) inline void TArray<FOldFontPage>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FOldFontPage();
    FArray::Remove(Index, Count, sizeof(FOldFontPage));
}
template <> __declspec(noinline) inline void TArray<FOldFontPage>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FOldFontPage();
    FArray::Empty(sizeof(FOldFontPage), Slack);
}

inline FArchive &operator<<(FArchive &Ar, FFontCharacter &C)
{
    return Ar << C.StartU << C.StartV << C.USize << C.VSize << C.TextureIndex;
}

inline FArchive &operator<<(FArchive &Ar, FCharacterMap::FPair &P) { return Ar << P.Key << P.Value; }

inline FArchive &operator<<(FArchive &Ar, FCharacterMap &M)
{
    Ar << M.Pairs;
    if (Ar.IsLoading())
        M.Rehash();
    return Ar;
}

#endif
