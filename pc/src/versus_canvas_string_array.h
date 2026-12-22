// versus_canvas_string_array.h -- arrays of strings as the canvas builds them
#ifndef VERSUS_CANVAS_STRING_ARRAY_H
#define VERSUS_CANVAS_STRING_ARRAY_H

#include "versus_canvas_font_metrics.h"
#include "versus_app_memzero.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);

    // FAKEMATCH: the original is FArray::Add, 0x44e0, which the link expands in some callers.
    __forceinline INT AddInPlace(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
    // FAKEMATCH: the original is FArray::AddZeroed, 0x15400, expanded with the Add inside it.
    __forceinline INT AddZeroedInPlace(INT ElementSize, INT Count)
    {
        INT Index = AddInPlace(Count, ElementSize);
        appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
        return Index;
    }
    // FAKEMATCH: the original is FArray::AddZeroed, 0x15400, expanded with a call of Add.
    __forceinline INT AddZeroedByCall(INT ElementSize, INT Count)
    {
        INT Index = Add(Count, ElementSize);
        appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
        return Index;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }

    // FAKEMATCH: the original is AddZeroed below; each caller names the way retail expands it.
    __forceinline INT AddZeroedInPlace(INT Count = 1)
    {
        return FArray::AddZeroedInPlace(sizeof(T), Count);
    }
    // FAKEMATCH: the original is AddZeroed below; each caller names the way retail expands it.
    __forceinline INT AddZeroedByCall(INT Count = 1)
    {
        return FArray::AddZeroedByCall(sizeof(T), Count);
    }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
};

class FString : public TArray<TCHAR> {
public:
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString Left(INT Count) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

#endif
