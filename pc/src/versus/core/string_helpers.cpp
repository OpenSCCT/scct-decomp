// string_helpers.cpp -- FString: comparing, emptying and formatted text

#include "../build.h"
#include "misc.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "containers.h"
#include "../engine/engine_stats.h"
#include <stdarg.h>

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// CompareStrings: the elements are pointers to strings
INT __cdecl CompareStrings(const void *A, const void *B)
{
    return appStricmp(***(const FString **)A, ***(const FString **)B);
}

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

// FString::Empty: frees the text.
__declspec(noinline) void FString::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FString::operator==: compares without regard to case.
__declspec(noinline) UBOOL FString::operator==(const TCHAR *Other) const
{
    return appStricmp(**this, Other) == 0;
}

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, unsigned int Count,
    const TCHAR *Format, va_list Args);

FString __cdecl FString::Printf(const TCHAR *Format, ...)
{
    TCHAR Buffer[4096];
    va_list Args;
    va_start(Args, Format);
    _vsnwprintf(Buffer, sizeof(Buffer) / sizeof(Buffer[0]), Format, Args);
    va_end(Args);
    return FString(Buffer);
}

// Scaffolding for the link, not part of the units.
FString *MakeString();
void Escape(void *);
extern const TCHAR SomeText[];
UBOOL Driver_f720()
{
    Escape(&GMalloc);
    FString *A = MakeString();
    A->Empty();
    A[1].Empty();
    Escape(A);
    return *MakeString() == SomeText;
}
