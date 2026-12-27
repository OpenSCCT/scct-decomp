// level_archives.cpp -- ULevel::Serialize, loads and saves a level

#include "level_serialize_layout.h"

// ULevel::Serialize
void ULevel::Serialize(FArchive &Ar)
{
    ULevelBase::Serialize(Ar);
    FLOAT Time = (FLOAT)TimeSeconds;
    if (Ar.Ver() < 150) {
        Ar << (UObject *&)Model;
        if (Ar.IsLoading() && GSys->Platform > 0) {
            switch (GSys->CurrentPlatform) {
            case 1:
                bPCModel = 1;
                PCModel = Model;
                break;
            case 2:
            case 3:
                bConsoleModel = 1;
                ConsoleModel = Model;
                break;
            }
        }
    } else if (Ar.IsLoading()) {
        Ar << bPCModel;
        if (bPCModel)
            Ar << (UObject *&)PCModel;
        Ar << bConsoleModel;
        if (bConsoleModel)
            Ar << (UObject *&)ConsoleModel;
        Model = bPCModel ? PCModel : ConsoleModel;
        if (GSys->Platform > 0) {
            switch (GSys->CurrentPlatform) {
            case 1:
                Model = bPCModel ? PCModel : ConsoleModel;
                break;
            case 2:
            case 3:
                Model = bConsoleModel ? ConsoleModel : PCModel;
                break;
            }
        }
    } else if (GSys->Platform > 0) {
        Ar << bPCModel;
        if (bPCModel)
            Ar << (UObject *&)PCModel;
        Ar << bConsoleModel;
        if (bConsoleModel)
            Ar << (UObject *&)ConsoleModel;
    } else {
        bPCModel = 1;
        Ar << bPCModel;
        Ar << (UObject *&)Model;
        Ar << bConsoleModel;
        bPCModel = 0;
    }
    Ar << Time;
    Ar << (UObject *&)FirstDeleted;
    for (INT i = 0; i < 16; i++)
        Ar << unk_150[i];
    if (Ar.Ver() > 62)
        Ar << TravelInfo;
    else if (Ar.Ver() >= 61) {
        TArray<FString> Names;
        TArray<FString> Items;
        Ar << Names << Items;
        TravelInfo = FStringMap();
        for (INT i = 0; i < Names.Num(); i++)
            TravelInfo.Set(*Names(i), *Items(i));
    }
    if (Model && !Ar.IsTrans())
        Ar.Preload((UObject *)Model);
    if (Ar.Ver() > 123)
        Ar << GeometricIndex;
}

// The bodies are those of the units under the names ULevel::Serialize calls them by. Never a unit
// of its own.

// The link reads the functions below as context. Other sources record them.

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);
DWORD appStrihash(const TCHAR *Text);

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return (BYTE *)Array.Data + Index * Size;
}
inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FString::operator=: the function of the unit.
__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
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

// The function of the unit.
template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

// The function of the unit.
template <class T> __declspec(noinline) TArray<T> &TArray<T>::operator=(const TArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) T(Other(i));
    }
    return *this;
}

// The function of the unit.
template <class TK, class TI> __declspec(noinline) TMapBase<TK, TI>::~TMapBase()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// The function of the unit.
template <class TK, class TI> __declspec(noinline) void TMapBase<TK, TI>::Rehash()
{
    INT *NewHash = new (L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = appStrihash(*Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// The function of the unit.
template <class TK, class TI> __declspec(noinline)
TI &TMapBase<TK, TI>::Add(const TCHAR *InKey, const TCHAR *InValue)
{
    TPair &Pair = *new (Pairs) TPair(InKey, InValue);
    INT iHash = appStrihash(*Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// The function of the unit.
template <class TK, class TI> __declspec(noinline)
TI &TMapBase<TK, TI>::Set(const TCHAR *InKey, const TCHAR *InValue)
{
    for (INT i = Hash[appStrihash(InKey) & (HashCount - 1)]; i != -1; ) {
        TPair &Pair = Pairs(i);
        if (Pair.Key == InKey) {
            Pair.Value = InValue;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return Add(InKey, InValue);
}

template class TMapBase<FString, FString>;
template TArray<FStringMap::TPair> &TArray<FStringMap::TPair>::operator=(
    const TArray<FStringMap::TPair> &);
