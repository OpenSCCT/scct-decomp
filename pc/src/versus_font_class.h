// versus_font_class.h -- UFont: texture pages, characters and the code page remap table
//
// Class name from the vtable's exports. Member names follow their roles; the archive and array
// classes are laid out as retail uses them.
#ifndef VERSUS_FONT_CLASS_H
#define VERSUS_FONT_CLASS_H

typedef unsigned short TCHAR;
typedef unsigned short _WORD;
typedef unsigned char BYTE;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef int INT;

#include "versus_app_memzero.h"

class UObject;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

inline void *operator new(unsigned int, void *Mem) { return Mem; }
inline void *operator new[](unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

struct FCompactIndex {
    INT Value;
};

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD InNum, DWORD InMax);
    virtual FArchive &operator<<(class FName &N);
    virtual FArchive &operator<<(UObject *&Res);

    INT Ver() { return ArVer; }
    UBOOL IsLoading() { return ArIsLoading; }
    UBOOL IsSaving() { return ArIsSaving; }

    friend FArchive &operator<<(FArchive &Ar, BYTE &B) { Ar.Serialize(&B, 1); return Ar; }
    friend FArchive &operator<<(FArchive &Ar, _WORD &W) { Ar.Serialize(&W, 2); return Ar; }
    friend FArchive &operator<<(FArchive &Ar, INT &I) { Ar.Serialize(&I, 4); return Ar; }
    friend FArchive &operator<<(FArchive &Ar, DWORD &D) { Ar.Serialize(&D, 4); return Ar; }
    friend FArchive &operator<<(FArchive &Ar, FCompactIndex &I);

    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    __declspec(noinline) INT Add(INT Count, INT ElementSize);
    __declspec(noinline) void Empty(INT ElementSize, INT Slack);
    __declspec(noinline) void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
    void CountBytes(FArchive &Ar) { Ar.CountBytes(ArrayNum * sizeof(T), ArrayMax * sizeof(T)); }
    // FAKEMATCH: the original calls FArray::AddZeroed, 0x15400, which calls FArray::Add. Retail
    // expands both calls in the one place that uses this; here the growth is written out.
    __forceinline INT AddZeroed(INT Count = 1)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
        appMemzero(&(*this)(Index), Count * sizeof(T));
        return Index;
    }
    void Remove(INT Index, INT Count = 1);
    void Empty(INT Slack = 0);
    INT AddItem(const T &Item);

    friend FArchive &operator<<(FArchive &Ar, TArray &A)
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
};

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &((T *)Array.Data)[Index];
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
    UObject *Texture;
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

// Where one character lies and on which page: 20 bytes.
struct FFontCharacter {
    INT StartU, StartV;
    INT USize, VSize;
    BYTE TextureIndex;

    friend FArchive &operator<<(FArchive &Ar, FFontCharacter &C)
    {
        return Ar << C.StartU << C.StartV << C.USize << C.VSize << C.TextureIndex;
    }
};

// One pair of the remap table: 8 bytes.
struct FCharRemapPair {
    INT HashNext;
    _WORD Key;
    _WORD Value;

    friend FArchive &operator<<(FArchive &Ar, FCharRemapPair &P) { return Ar << P.Key << P.Value; }
};

// Character codes to character indices: 0x14 bytes.
class FCharRemapTable {
public:
    TArray<FCharRemapPair> Pairs;
    INT *Hash;
    INT HashCount;

    __declspec(noinline) FCharRemapTable() : Hash(0), HashCount(8) { Rehash(); }
    void Rehash();

    friend FArchive &operator<<(FArchive &Ar, FCharRemapTable &M)
    {
        Ar << M.Pairs;
        if (Ar.IsLoading())
            M.Rehash();
        return Ar;
    }
};

class UObject {
public:
    virtual ~UObject();
    virtual void Serialize(FArchive &Ar);

    BYTE unk_4[0x24];

    UObject() {}
};

class UFont : public UObject {
public:
    TArray<FFontCharacter> Characters;      // 0x28
    TArray<UObject *> Textures;             // 0x34
    FCharRemapTable CharRemap;              // 0x40
    UBOOL IsRemapped;                       // 0x54
    INT Kerning;                            // 0x58

    UFont();
    virtual void Serialize(FArchive &Ar);
};

#endif
