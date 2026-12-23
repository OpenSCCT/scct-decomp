// versus_player_profile_files.h -- the profile files of the player profile's natives
//
// Apart from versus_player_profile_natives.h because these natives need the array of strings with
// its own destructor.
#pragma once
#include "versus_core_natives.h"
#include "versus_profile_directory.h"
#include "versus_core_file_manager.h"

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// The functions FArray has in retail that versus_core_natives.h does not declare.
class FStringArrayBase : public FArray {
public:
    void Empty(INT ElementSize, INT Slack);
};

// An array of strings, which destroys its elements.
template <> class TArray<FString> : public FStringArrayBase {
public:
    TArray() {}
    ~TArray();
    FString &operator()(INT Index) { return ((FString *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void Empty(INT Slack = 0);
};

inline void *operator new(unsigned int, TArray<FString> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(FString));
    return &Array(Index);
}

// SBase.SPlayerProfile
class USPlayerProfile : public UObject {
public:
    DECLARE_NATIVE(execDeleteProfile)
    DECLARE_NATIVE(execGetProfileList)
};
