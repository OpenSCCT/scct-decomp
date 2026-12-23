// string_operators_2.cpp -- FString::operator==

#include "../build.h"
#include "../../unreal_types.h"
#include "containers.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR*, const TCHAR*);

inline INT appStricmp(const TCHAR* A, const TCHAR* B) { return _wcsicmp(A, B); }

// FString::operator==: case-insensitive FString comparison.
UBOOL FString::operator==(const FString& Other) const
{
    return appStricmp(**this, *Other) == 0;
}
