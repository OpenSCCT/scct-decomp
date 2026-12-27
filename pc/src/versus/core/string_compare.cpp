// string_compare.cpp -- FString::operator!=
//
// The constructor from a part of a text is here only for the link.

#include "../build.h"
#include "../../unreal_types.h"
#include "containers.h"
#include "array_construct.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT Max);

// FString::FString
FString::FString(INT InCount, const TCHAR *InSrc)
    : TArray<TCHAR>(InCount ? InCount + 1 : 0)
{
    if (ArrayNum)
        appStrncpy((TCHAR *)Data, InSrc, InCount + 1);
}

// FString::operator!=
UBOOL FString::operator!=(const TCHAR *Other) const
{
    return _wcsicmp(**this, Other) != 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_15460(const FString *S, const FString *S2, const TCHAR *T, const TCHAR *U)
{
    Escape((void *)(*S != T));
    Escape((void *)(*S2 != U));
    Escape((void *)(*S != U));
}
