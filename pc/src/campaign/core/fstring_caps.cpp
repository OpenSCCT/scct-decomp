// fstring_caps.cpp -- FString: the constructor from plain characters and the copy in capitals
//
// Both are compiled as the engine is, without exception frames. Caps shows that the constructor
// stands in the same file: the compiler knows there that it keeps no pointer to the new text.
#include "containers.h"

// FString::FString: a copy of plain characters
FString::FString(const TCHAR *In) : TArray<TCHAR>(*In ? (appStrlen(In) + 1) : 0)
{
    if (ArrayNum)
        appMemcpy(Data, In, ArrayNum * sizeof(TCHAR));
}

// FString::Caps: a copy in capitals
FString FString::Caps() const
{
    FString New(**this);
    for (INT i = 0; i < ArrayNum; i++)
        New(i) = appToUpper(New(i));
    return New;
}
