// versus_load_map_link.cpp -- what UGameEngine::LoadMap calls, linked in as context
//
// The functions at 0x121c0, 0x134550, 0x1345b0, 0xe97d0, 0xeddf0, 0xf5500 and 0xf5660 under the
// names LoadMap calls them by. They give it retail's register conventions. Never a unit of its own.
#include "versus_load_map_layout.h"

extern "C" __declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B,
                                                       unsigned int Count);

__declspec(noinline) UBOOL FURL::HasOption(const TCHAR *Test) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (_wcsicmp(*Op(i), Test) == 0)
            return 1;
    }
    return 0;
}

__declspec(noinline) const TCHAR *FURL::GetOption(const TCHAR *Match, const TCHAR *Default) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (_wcsnicmp(*Op(i), Match, (INT)wcslen(Match)) == 0)
            return *Op(i) + (INT)wcslen(Match);
    }
    return Default;
}

// The array assignment of the units at 0xc6a0 and 0x150f0.
template <class T> __declspec(noinline) TArray<T> &TArray<T>::operator=(const TArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (&(*this)(Add())) T(Other(i));
    }
    return *this;
}
template TArray<FString> &TArray<FString>::operator=(const TArray<FString> &Other);
template TArray<FTravelInfo::TPair> &TArray<FTravelInfo::TPair>::operator=(
    const TArray<FTravelInfo::TPair> &Other);

void __cdecl appThrowf(const TCHAR *Format, ...);

inline UBOOL IsChildOf(UClass *Class, UClass *Base)
{
    for (; Class; Class = (UClass *)Class->SuperField)
        if (Class == Base)
            return 1;
    return Base == 0;
}

// The function of the unit at 0x1b390.
__declspec(noinline) UClass *UObject::StaticLoadClass(UClass *BaseClass, UObject *InOuter,
                                                      FName PackageName, FName GroupName,
                                                      FName ObjectName, const TCHAR *Filename,
                                                      DWORD LoadFlags, UPackageMap *Sandbox)
{
    try {
        UClass *Class = (UClass *)StaticLoadObject(UClass::StaticClass(), InOuter, PackageName,
                                                   GroupName, ObjectName, Filename, LoadFlags | 2,
                                                   Sandbox);
        if (Class && !IsChildOf(Class, BaseClass))
            appThrowf(L"%s is not a child class of %s.%s", Class->GetFullName(),
                      BaseClass->GetFullName());
        return Class;
    } catch (const TCHAR *Error) {
        SafeLoadError(LoadFlags, Error, Error);
        return 0;
    }
}

DWORD appStrihash(const TCHAR *Text);

// The function of the units at 0x14850 and 0x1f9c0.
template <class TK, class TV> __declspec(noinline) void TMapBase<TK, TV>::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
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
template void TMapBase<FString, FString>::Rehash();
template void TMapBase<FString, DWORD>::Rehash();

__declspec(noinline) void AGameInfo::eventInitGame(const FString &Options, FString &Error)
{
    struct InitGameParms {
        FString Options;
        FString Error;
    } Parms;
    Parms.Options = Options;
    Parms.Error = Error;
    ProcessEvent(FindFunctionChecked(NAME_InitGame), &Parms);
    Error = Parms.Error;
}

__declspec(noinline) void ULevel::EmptyLists()
{
    ActorLists[0].Empty();
    ActorLists[1].Empty();
    ActorLists[2].Empty();
    ActorLists[3].Empty();
    ActorLists[4].Empty();
    ActorLists[5].Empty();
    ActorLists[6].Empty();
    ActorLists[7].Empty();
    ActorLists[8].Empty();
    unk_138 = 0;
}

// FAKEMATCH: the original is an ordinary function (0x112e60); the link passes its argument on the
// stack.
void __stdcall UnnamedFunc_a12e60(void *Global);
extern INT GUnnamedGlobal_f5660;            // 0x10ca7068

__declspec(noinline) void ULevel::SetLevelSetting(INT Mode)
{
    UnnamedFunc_a12e60(&GUnnamedGlobal_f5660);
    GetLevelInfo()->DetailMode = Mode;
    if (GetLevelInfo()->Game)
        GetLevelInfo()->Game->eventDetailChange();
    for (INT i = 0; i < Actors.Num(); i++)
        if (Actors(i))
            Actors(i)->StaticFilterState = 0;
}

// ParseParam (0x121c0): FOutputDevice::Logf passes it the command line in a register, and that
// decides where Logf takes its own object.
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of a unit.
void Escape(const void *);
void Driver_LoadMapCallees(FURL *A, const TCHAR *Text, ULevel *Level, AGameInfo *Game,
                           AActor *Actor, FString *Strings)
{
    Escape(&GMalloc);
    Escape((void *)&GMath_Zero);
    Escape((void *)&GMath_UnitZ);
    Escape(A->HasOption(Text) ? A->GetOption(Text, Text + 1) : A->GetOption(Text + 2, 0));
    if (A[1].HasOption(Text + 3))
        Game->eventInitGame(Strings[0], Strings[1]);
    Game[1].eventInitGame(Strings[1], Strings[2]);
    Level->SetLevelSetting(Actor->Role);
    Level[1].SetLevelSetting(0);
    Level->SortActor(Actor);
    Level[1].SortActor(Actor + 1);
    A[0] = A[1];
    Escape(A);
    A[2] = A[0];
    Escape(A);
    A[1] = A[2];
}
