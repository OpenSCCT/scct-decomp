// versus_canvas_string_array_link.cpp -- FArray and FString linked in as context for their callers
//
// This file is never a unit of its own. Link-time code generation expands some calls of
// FArray::Add in place, so units that show it name this file as ltcg_context.
#include "versus_canvas_string_array.h"
#include "versus_app_memzero.h"

#include <stdarg.h>

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *, unsigned int, const TCHAR *,
    va_list);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
    unsigned int Count);

// FArray::Add
__declspec(noinline) INT FArray::Add(INT Count, INT ElementSize)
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

// FArray::AddZeroed
__declspec(noinline) INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// FArray::Remove
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize,
                   (BYTE *)Data + (Index + Count) * ElementSize,
                   (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (ArrayNum) {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            } else {
                GMalloc->Free(Data);
                Data = 0;
            }
        }
    }
}

// FString's constructor from text
FString::FString(const TCHAR *In)
{
    ArrayMax = ArrayNum = *In ? (INT)wcslen(In) + 1 : 0;
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"Farray::protectedcstor");
    if (ArrayNum)
        appMemcpy(Data, In, ArrayNum * sizeof(TCHAR));
}

// FString::operator=
FString &FString::operator=(const FString &Other)
{
    if ((Other.Data || Data) && this != &Other) {
        ArrayMax = ArrayNum = Other.ArrayNum;
        if (!ArrayNum) {
            if (Data) {
                ArrayMax = ArrayNum;
                GMalloc->Free(Data);
                Data = 0;
                return *this;
            }
        }
        if (ArrayNum && !Data)
            Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
        appMemcpy(Data, Other.Data, ArrayNum * sizeof(TCHAR));
    }
    return *this;
}

// FString::Printf
FString __cdecl FString::Printf(const TCHAR *Format, ...)
{
    TCHAR Buffer[4096];
    va_list Args;
    va_start(Args, Format);
    _vsnwprintf(Buffer, sizeof(Buffer) / sizeof(Buffer[0]), Format, Args);
    va_end(Args);
    return FString(Buffer);
}

// FString::~FString
FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// Retail also calls both from objects built without link-time code generation, so they keep the
// ordinary calling convention. Their addresses have the same effect.
INT (FArray::*GStringArrayLinkAdd)(INT, INT) = &FArray::Add;
void (FArray::*GStringArrayLinkRemove)(INT, INT, INT) = &FArray::Remove;
