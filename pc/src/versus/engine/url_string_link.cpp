// url_string_link.cpp -- the engine's string class for FURL::String, linked in as context
//
// The bodies of core/fstring_link.cpp, with the ones the link expands in place in some
// callers left open to it. Never a unit of its own.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_construct.h"

typedef char *va_list;
#define va_start(List, Last) (List = (va_list)&Last + sizeof(Last))
#define va_end(List) (List = (va_list)0)

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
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

inline INT AddChars(FArray *Array, INT Count) { return Array->Add(Count, sizeof(TCHAR)); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

FString &FString::operator+=(const TCHAR *Str)
{
    if (*Str) {
        if (ArrayNum) {
            INT Index = ArrayNum - 1;
            AddChars(this, (INT)wcslen(Str));
            appStrcpy((TCHAR *)Data + Index, Str);
        } else {
            AddChars(this, (INT)wcslen(Str) + 1);
            appStrcpy((TCHAR *)Data, Str);
        }
    }
    return *this;
}

// FString::operator!=
DWORD FString::operator!=(const FString &Other) const
{
    return _wcsicmp(**this, *Other) != 0;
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
