// containers.h -- the engine's dynamic arrays and strings
//
// The bodies that retail keeps out of line in some callers and expands in others are in headers of
// their own, versus_array_*.h: a source includes the ones that its functions have in line.
#ifndef VERSUS_CORE_CONTAINERS_H
#define VERSUS_CORE_CONTAINERS_H

// unreal_containers.h is the Campaign's version of this file.
#define UNREAL_CONTAINERS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"

class FArchive;

// Names the constructors that leave an object as it is. The name of the constant is invented.
enum ENoInit { E_NoInit };

// The untyped storage of every dynamic array. FArray is the tag of its allocations.
class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(ENoInit) {}
    FArray(INT InNum, INT ElementSize);
    ~FArray();

    __forceinline INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);
    void Insert(INT Index, INT Count, INT ElementSize);
    void InsertZeroed(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Realloc(INT ElementSize);
    void Empty();
    void Empty(INT ElementSize, INT Slack);
    void Shrink(INT ElementSize);
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(ENoInit) : FArray(E_NoInit) {}
    TArray(INT InNum) : FArray(InNum, sizeof(T)) {}
    TArray(const TArray &Other);
    ~TArray();
    TArray &operator=(const TArray &Other);

    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    T Pop();
    T &Last(INT Count = 0) { return ((T *)Data)[ArrayNum - Count - 1]; }
    UBOOL IsValidIndex(INT Index) const { return Index >= 0 && Index < ArrayNum; }

    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    INT AddItem(const T &Item);
    INT AddUniqueItem(const T &Item);
    void Insert(INT Index, INT Count = 1);
    void InsertZeroed(INT Index, INT Count = 1);
    void InsertItem(INT Index, const T &Item);
    void Remove(INT Index, INT Count = 1);
    INT RemoveItem(const T &Item);
    void Empty();
    void Empty(INT Slack);
    void Shrink();
    UBOOL FindItem(const T &Item, INT &Index) const;
    INT FindItemIndex(const T &Item) const;
    void CountBytes(FArchive &Ar);
};

// An array member that the class defaults have already filled when the constructor runs.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() : TArray<T>(E_NoInit) {}

    T &operator()(INT Index) { return TArray<T>::operator()(Index); }       // 0xe59f0 for sounds
    const T &operator()(INT Index) const { return TArray<T>::operator()(Index); }
};

// A dynamic string: an array of characters that includes the terminating zero.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(ENoInit) : TArray<TCHAR>(E_NoInit) {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    FString(const ANSICHAR *In);
    FString(INT InCount, const TCHAR *InSrc);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);

    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    INT Len() const { return Num() ? Num() - 1 : 0; }

    UBOOL operator==(const FString &Other) const;
    UBOOL operator==(const TCHAR *Other) const;
    UBOOL operator!=(const FString &Other) const;
    UBOOL operator!=(const TCHAR *Other) const;

    FString &operator+=(const TCHAR *Str);
    FString &operator+=(const FString &Str) { return *this += *Str; }
    FString operator+(const TCHAR *Str) const;
    FString operator+(const FString &Str) const;
    FString &operator*=(const TCHAR *Str);
    FString operator*(const TCHAR *Str) const;
    FString operator*(const FString &Str) const;

    FString Left(INT Count) const;
    FString Right(INT Count) const;
    FString LeftChop(INT Count) const; // all but the last Count characters; the name is invented
    FString Mid(INT Start, INT Count = 0x7fffffff) const;
    INT InStr(const TCHAR *SubStr, UBOOL Right = 0) const;
    INT InStr(const FString &SubStr, UBOOL Right = 0) const { return InStr(*SubStr, Right); }
    UBOOL Split(const FString &InS, FString *LeftS, FString *RightS, UBOOL Right = 0) const;
    FString Caps() const;
    void Empty();
    static FString __cdecl Printf(const TCHAR *Fmt, ...);
};

#endif
