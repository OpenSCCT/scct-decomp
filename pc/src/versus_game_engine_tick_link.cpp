// versus_game_engine_tick_link.cpp -- what UGameEngine::Tick calls, linked in as context
//
// The functions at 0x14200, 0x14850, 0x150f0, 0x15460, 0xab0d0, 0xedba0 and 0xedbc0
// under the names the game engine calls them by. They give callers
// retail's register conventions. Never a unit of its own.
#include "versus_game_engine_layout.h"

DWORD appStrihash(const TCHAR *Text);
FString &AddPair(FTravelInfo &Info, const TCHAR *Key, const TCHAR *Value);
void CopyPair(FTravelPair &Dest, const FTravelPair &Src);
void DestroyPair(FTravelPair *Pair);

// FAKEMATCH: the original is FString::operator!=, 0x15460.
__declspec(noinline) UBOOL __stdcall TextDiffers(const FString &Text, const TCHAR *Other)
{
    return _wcsicmp(*Text, Other) != 0;
}

// FAKEMATCH: the original is TMapBase<FString, FString>::Rehash, 0x14850.
__declspec(noinline) void FTravelInfo::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        FTravelPair &Pair = Pairs(i);
        INT iHash = appStrihash(*Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// FAKEMATCH: the original is TArray<TPair>::Empty.
__declspec(noinline) void EmptyPairs(FTravelPairs &Pairs, INT Slack)
{
    for (INT i = 0; i < Pairs.ArrayNum; i++)
        DestroyPair(&Pairs(i));
    Pairs.Empty(Slack);
}

// FAKEMATCH: the original is TArray<TPair>::operator=, 0x150f0.
__declspec(noinline) FTravelPairs &FTravelPairs::operator=(const FTravelPairs &Other)
{
    if (this != &Other) {
        EmptyPairs(*this, Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++) {
            INT Index = FArray::Add(1, sizeof(FTravelPair));
            CopyPair((*this)(Index), Other(i));
        }
    }
    return *this;
}

// FAKEMATCH: the original is the constructor of TMap<FString, FString>, 0x14200.
FTravelInfo::FTravelInfo() : Hash(0), HashCount(8)
{
    Rehash();
}

// FAKEMATCH: the original is the destructor of TMap<FString, FString>, 0xab0d0.
FTravelInfo::~FTravelInfo()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// FAKEMATCH: the original is TMapBase<FString, FString>::operator=, 0xedba0.
__declspec(noinline) FTravelInfo &FTravelInfo::operator=(const FTravelInfo &Other)
{
    Pairs = Other.Pairs;
    HashCount = Other.HashCount;
    Rehash();
    return *this;
}

// FAKEMATCH: the original is TMapBase<FString, FString>::Set, 0xedbc0.
FString &FTravelInfo::Set(const TCHAR *Key, const TCHAR *Value)
{
    for (INT i = Hash[appStrihash(Key) & (HashCount - 1)]; i != -1; ) {
        FTravelPair &Pair = Pairs(i);
        if (_wcsicmp(*Pair.Key, Key) == 0) {
            Pair.Value = Value;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return AddPair(*this, Key, Value);
}

// Scaffolding for the link, not part of a unit.
void Driver_TravelInfo(FTravelInfo *Infos, const TCHAR *Text, FString *Error)
{
    FTravelInfo Local;
    Local = Infos[0];
    Infos[1] = Local;
    Local.Set(Text, Text + 1);
    Infos[1].Set(Text + 1, TextDiffers(Error[0], Text) ? Text : Text + 2);
    TextDiffers(Error[1], Text + 3);
}
