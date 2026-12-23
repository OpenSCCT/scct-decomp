// string_not_equal.cpp -- FString::operator!=, which ignores case
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

// FString::operator!=
UBOOL FString::operator!=(const FString &Other) const
{
    return appStricmp(**this, *Other) != 0;
}
