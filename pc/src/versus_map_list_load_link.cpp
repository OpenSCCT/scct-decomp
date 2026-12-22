// versus_map_list_load_link.cpp -- callees of FMapListManager::LoadMaps, as link context
//
// The link derives the registers a function takes its arguments in from its body.
#include "versus_array_storage.h"
#include "versus_app_memzero.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Source, unsigned int Count);
__declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Source, unsigned int Count);
}

// FArray::AddZeroed, 0x15400
__declspec(noinline) INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero(static_cast<BYTE *>(Data) + Index * ElementSize, Count * ElementSize);
    return Index;
}

// FArray::Remove, 0x119c0
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            }
        }
    }
}

// Objects built without link-time code generation call this one too, which holds it to the
// ordinary member convention. Taking its address has the same effect here.
void (FArray::*GMapListLinkRemove)(INT, INT, INT) = &FArray::Remove;

template <class T> class TArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    __declspec(noinline) void Empty(INT Slack = 0)
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        FArray::Empty(sizeof(T), Slack);
    }
};

class FString : public TArray<TCHAR> {
public:
    FString(const FString &Other);
    FString(INT Count, const TCHAR *Source);
    ~FString();
    FString &operator=(const FString &Other);
    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    INT Len() const { return Num() ? Num() - 1 : 0; }
    FString Left(INT Count) const;
    FString Right(INT Count) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);
    bool operator==(const TCHAR *Other) const { return wcscmp(**this, Other) == 0; }
    bool operator==(const FString &Other) const { return wcscmp(**this, *Other) == 0; }
};

class FMapListManager {
public:
    bool NamesMatch(const TCHAR *Name, const TCHAR *Pattern);
    INT MoveMatchToFront(INT Start, INT Number);

    BYTE            unk_00[0x28];
    TArray<FString> Maps;               // 0x28
};

// 0xe3130: compares two names of one length; a star matches any character
__declspec(noinline) bool FMapListManager::NamesMatch(const TCHAR *Name, const TCHAR *Pattern)
{
    INT Len = (INT)wcslen(Name);
    if (Len != (INT)wcslen(Pattern))
        return false;
    for (INT i = 0; i < Len; i++) {
        TCHAR A = *Name++;
        TCHAR B = *Pattern++;
        if (A == '*' || B == '*')
            continue;
        if (A >= 'a' && A <= 'z')
            A += 'A' - 'a';
        if (B >= 'a' && B <= 'z')
            B += 'A' - 'a';
        if (A != B)
            return false;
    }
    return true;
}

// 0xe3610: moves the map with a number to Start and returns the place after it
__declspec(noinline) INT FMapListManager::MoveMatchToFront(INT Start, INT Number)
{
    FString Suffix = FString::Printf(L"%02i", Number);
    for (INT i = Start; i < Maps.Num(); i++) {
        if ((Maps(i).Len() > 6 && Maps(i).Right(4) == L"?ERR"
             && Maps(i).Left(Maps(i).Len() - 4).Right(2) == Suffix)
            || (Maps(i).Len() > 2 && Maps(i).Right(2) == Suffix)) {
            if (i == Start)
                return Start + 1;
            FString Temp(Maps(i));
            Maps(i) = Maps(Start);
            Maps(Start) = Temp;
            return Start + 1;
        }
    }
    return Start;
}
