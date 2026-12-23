// linker_name_text_parts_link.cpp -- FString::Left for the name entry serializer, linked in as
// context for the linker constructor. Not a unit. The string class has another name here because
// the constructor expands its own copy of the string destructor.
#define FString FEntryString
#include "../core/text.h"
#include "../core/array_construct.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src,
    unsigned int Count);

inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}

// FString::FString
__declspec(noinline) FString::FString(INT InCount, const TCHAR *InSrc)
    : TArray<TCHAR>(InCount ? InCount + 1 : 0)
{
    if (ArrayNum)
        appStrncpy(static_cast<TCHAR *>(Data), InSrc, InCount + 1);
}

// FString::Left
__declspec(noinline) FString FString::Left(INT Count) const
{
    FString Part(Clamp(Count, 0, Len()), **this);
    return Part;
}
