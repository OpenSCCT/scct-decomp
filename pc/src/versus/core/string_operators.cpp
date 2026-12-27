// string_operators.cpp -- FString: assignment and comparison, and the output device behind a string

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"
#include "string_output_device.h"
#include "../../unreal_types.h"

extern "C" __declspec(dllimport) size_t __cdecl wcslen(const TCHAR *);
extern "C" void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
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
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

// FString::operator+
FString FString::operator+(const TCHAR* Str) const
{
    return FString(*this) += Str;
}

// FStringOutputDevice::FStringOutputDevice
FStringOutputDevice::FStringOutputDevice(const TCHAR *InStr)
    : FString(InStr)
{
}

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR*, const TCHAR*);

inline INT appStricmp(const TCHAR* A, const TCHAR* B) { return _wcsicmp(A, B); }

// FString::operator==: case-insensitive FString comparison.
UBOOL FString::operator==(const FString& Other) const
{
    return appStricmp(**this, *Other) == 0;
}

// FString::operator!=, which ignores case as well
UBOOL FString::operator!=(const FString &Other) const
{
    return appStricmp(**this, *Other) != 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_4750(FString *S, const TCHAR *T) { Escape(&GMalloc); *S = T; }
