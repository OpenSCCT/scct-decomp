// string.cpp -- FString: construction, comparison, search and conversion

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_construct.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

inline INT appStrlen(const TCHAR *S) { return (INT)wcslen(S); }
inline TCHAR *appStrcpy(TCHAR *D, const TCHAR *S) { return wcscpy(D, S); }

FString::FString(const FString &Other)
    : TArray<TCHAR>(Other.ArrayNum)
{
    if (ArrayNum)
        appMemcpy(Data, Other.Data, ArrayNum * sizeof(TCHAR));
}

FString::FString(const TCHAR *In)
    : TArray<TCHAR>(*In ? appStrlen(In) + 1 : 0)
{
    if (ArrayNum)
        appMemcpy(Data, In, ArrayNum * sizeof(TCHAR));
}

FString &FString::operator=(const FString &Other)
{
    if ((Other.Data || Data) && this != &Other)
    {
        ArrayMax = ArrayNum = Other.ArrayNum;
        if (!ArrayNum)
        {
            if (Data)
            {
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

#include "fstring_destructor.inl"

FString &FString::operator+=(const TCHAR *Str)
{
    if (*Str)
    {
        INT Num = ArrayNum;
        INT Len = appStrlen(Str);
        if (Num)
        {
            FArray::Add(Len, sizeof(TCHAR));
            appStrcpy((TCHAR *)Data + Num - 1, Str);
        }
        else
        {
            FArray::Add(Len + 1, sizeof(TCHAR));
            appStrcpy((TCHAR *)Data, Str);
        }
    }
    return *this;
}
