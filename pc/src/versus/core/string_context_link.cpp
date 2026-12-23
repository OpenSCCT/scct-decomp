// string_context_link.cpp -- the engine's string class, linked in as context
//
// The companion of core/core_link.cpp for FString: never a unit of its own, only ltcg_context.
// The bodies follow the units in core/string.cpp, core/string_operators.cpp and
// core/fstring_printf.cpp, without the TArray base those spell out. core/string_users.cpp holds
// all but operator=(const TCHAR *) to the ordinary convention, as retail does.

#include <stdarg.h>
#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_construct.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *, unsigned int, const TCHAR *, va_list);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

__declspec(noinline) FString::FString(const FString &Other)
    : TArray<TCHAR>(Other.ArrayNum)
{
    if (ArrayNum)
        appMemcpy(Data, Other.Data, ArrayNum * sizeof(TCHAR));
}

__declspec(noinline) FString::FString(const TCHAR *In)
    : TArray<TCHAR>(*In ? (INT)wcslen(In) + 1 : 0)
{
    if (ArrayNum)
        appMemcpy(Data, In, ArrayNum * sizeof(TCHAR));
}

__declspec(noinline) FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

__declspec(noinline) FString &FString::operator=(const FString &Other)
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
        appMemcpy(Data, *Other, ArrayNum * sizeof(TCHAR));
    }
    return *this;
}

__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
{
    if ((const void *)Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

__declspec(noinline) FString &FString::operator+=(const TCHAR *Str)
{
    if (*Str) {
        INT Num = ArrayNum;
        INT Len = (INT)wcslen(Str);
        if (Num) {
            FArray::Add(Len, sizeof(TCHAR));
            wcscpy((TCHAR *)Data + Num - 1, Str);
        } else {
            FArray::Add(Len + 1, sizeof(TCHAR));
            wcscpy((TCHAR *)Data, Str);
        }
    }
    return *this;
}

FString __cdecl FString::Printf(const TCHAR *Format, ...)
{
    TCHAR Buffer[4096];
    va_list Args;
    va_start(Args, Format);
    _vsnwprintf(Buffer, sizeof(Buffer) / sizeof(Buffer[0]), Format, Args);
    va_end(Args);
    return FString(Buffer);
}
