// versus_string_not_equal.cpp -- FString::operator!=, which ignores case
#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

class FString {
public:
    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
    UBOOL operator!=(const FString &Other) const;

private:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// FString::operator!=
UBOOL FString::operator!=(const FString &Other) const
{
    return appStricmp(**this, *Other) != 0;
}
