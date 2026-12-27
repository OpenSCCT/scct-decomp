// map_list_load.cpp -- the list of maps on disk, in the order the menus show them

#include "../core/array_storage.h"
#include "../core/file_manager.h"
#include "../classes/object_globals.h"
#include "../core/containers.h"
#include "../core/array_remove.h"
#include "url.h"
#include "../core/app_memzero.h"
#include "../core/string_compare.h"
#include "../object/system_object.h"

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Source) { return wcscat(Dest, Source); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

template<class T> __forceinline TArray<T>::~TArray() { Remove(0, ArrayNum); }

// The maps found on disk. The member and method names are invented.
class FMapListManager {
public:
    void LoadMaps();
    bool NamesMatch(const TCHAR *Name, const TCHAR *Pattern);
    INT MoveMatchToFront(INT Start, INT Number);

    BYTE            unk_00[0x28];
    TArray<FString> Maps;               // 0x28
    FString         CurrentMap;         // 0x34
    INT             unk_40;
};

struct FGlobalContext {
    BYTE             unk_000[0x184];
    FMapListManager *MapList;           // 0x184
};
extern FGlobalContext *GGlobalContext;

// FMapListManager::LoadMaps fills the list once. The start-up map, the lobby and the training
// maps stay out. Maps with known numbers come first.
void FMapListManager::LoadMaps()
{
    FMapListManager *List = GGlobalContext->MapList;
    TArray<FString> &Names = List->Maps;
    if (Names.Num() > 0)
        return;
    List->unk_40 = 0;

    TCHAR Wildcard[256];
    appSprintf(Wildcard, L"*.%s", *FURL::DefaultMapExt);
    Names.Empty(0);
    for (INT bUser = 0; bUser < (UserPath[0] != 0) + 1; bUser++) {
        for (INT i = 0; i < GSys->Paths.Num(); i++) {
            // Only the search paths that hold maps.
            if (appStrstr(*GSys->Paths(i), Wildcard)) {
                TCHAR Path[256] = L"";
                if (bUser) {
                    appStrcat(Path, UserPath);
                    appStrcat(Path, L"System\\");
                }
                appStrcat(Path, *GSys->Paths(i));
                *appStrstr(Path, Wildcard) = 0;
                appStrcat(Path, Wildcard);
                TArray<FString> Files = GFileManager->FindFiles(Path, 1, 0);
                for (INT j = 0; j < Files.Num(); j++) {
                    if (appStricmp(*Files(j), L"Entry.sds") != 0
                        && appStricmp(*Files(j), L"Entry.sdc") != 0
                        && appStricmp(*Files(j), L"Lobby.sds") != 0
                        && appStricmp(*Files(j), L"Lobby.sdc") != 0
                        && !NamesMatch(*Files(j), L"TME**.sd*")
                        && !NamesMatch(*Files(j), L"TSP**.sd*")) {
                        INT Index = Names.AddZeroed();
                        Names(Index) = Files(j).Left(Files(j).Len() - 4);
                    }
                }
            }
        }
    }

    INT Next = MoveMatchToFront(0, 3);
    Next = MoveMatchToFront(Next, 5);
    Next = MoveMatchToFront(Next, 4);
    Next = MoveMatchToFront(Next, 6);
    Next = MoveMatchToFront(Next, 2);
    Next = MoveMatchToFront(Next, 1);
    INT Number;
    for (Number = 13; Number <= 19; Number++)
        Next = MoveMatchToFront(Next, Number);
    for (Number = 24; Number <= 28; Number++)
        Next = MoveMatchToFront(Next, Number);
    for (Number = 34; Number <= 63; Number++)
        Next = MoveMatchToFront(Next, Number);
    Next = MoveMatchToFront(Next, 8);
    Next = MoveMatchToFront(Next, 9);
    Next = MoveMatchToFront(Next, 10);
    Next = MoveMatchToFront(Next, 11);
    MoveMatchToFront(Next, 12);
}

// Scaffolding for the link, not part of the units.
void Driver_LoadMaps(FMapListManager *List, FMapListManager *Other)
{
    List->LoadMaps();
    Other->LoadMaps();
}

// The link derives the registers a function takes its arguments in from its body.

// The link reads the functions below as context. Other sources record them.

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Source, unsigned int Count);
__declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Source, unsigned int Count);
}

__declspec(noinline) INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero(static_cast<BYTE *>(Data) + Index * ElementSize, Count * ElementSize);
    return Index;
}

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

// Taking its address has the same effect here.
void (FArray::*GMapListLinkRemove)(INT, INT, INT) = &FArray::Remove;

template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

// FMapListManager::NamesMatch: compares two names of one length; a star matches any character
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

// FMapListManager::MoveMatchToFront: moves the map with a number to Start and returns the place
// after it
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
