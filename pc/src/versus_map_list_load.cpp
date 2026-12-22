// versus_map_list_load.cpp -- the list of maps on disk, in the order the menus show them
#include "versus_array_storage.h"

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Source) { return wcscat(Dest, Source); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

template <class T> class TArray : public FArray {
public:
    TArray() {}
    __forceinline ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Empty(INT Slack = 0);
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const TCHAR *Other);
    FString &operator=(const FString &Other);
    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : L""; }
    INT Len() const { return Num() ? Num() - 1 : 0; }
    FString Left(INT Count) const;
};

class FFileManager {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual void Virtual2() = 0;
    virtual void Virtual3() = 0;
    virtual void Virtual4() = 0;
    virtual void Virtual5() = 0;
    virtual void Virtual6() = 0;
    virtual void Virtual7() = 0;
    virtual void Virtual8() = 0;
    virtual void Virtual9() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Pattern, UBOOL bFiles, UBOOL bDirectories) = 0;
};
extern FFileManager *GFileManager;

// The part of the platform's settings that says where packages live.
struct FPlatformInfo_46cc {
    BYTE            unk_0[0x5c];
    TArray<FString> Paths;
};
extern FPlatformInfo_46cc *GPlatformInfo;

// Only the member used here is declared.
struct FURL {
    static FString DefaultMapExt;
};

extern TCHAR UserPath[];           // the user's own folder, or empty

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
    Names.Empty();
    for (INT bUser = 0; bUser < (UserPath[0] != 0) + 1; bUser++) {
        for (INT i = 0; i < GPlatformInfo->Paths.Num(); i++) {
            // Only the search paths that hold maps.
            if (appStrstr(*GPlatformInfo->Paths(i), Wildcard)) {
                TCHAR Path[256] = L"";
                if (bUser) {
                    appStrcat(Path, UserPath);
                    appStrcat(Path, L"System\\");
                }
                appStrcat(Path, *GPlatformInfo->Paths(i));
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

// Scaffolding for the link, not part of the unit.
void Driver_LoadMaps(FMapListManager *List, FMapListManager *Other)
{
    List->LoadMaps();
    Other->LoadMaps();
}
