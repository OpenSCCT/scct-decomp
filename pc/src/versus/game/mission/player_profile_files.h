// player_profile_files.h -- the profile files of the player profile's natives
//
// Apart from game/mission/player_profile_natives.h because these natives need the array of strings
// with its own destructor.
#pragma once
#include "../../script/core_natives.h"
#include "profile_directory.h"
#include "../../core/file_manager.h"
#include "../../core/containers.h"

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// The functions FArray has in retail that script/core_natives.h does not declare.
class FStringArrayBase : public FArray {
public:
    void Empty(INT ElementSize, INT Slack);
};

inline void *operator new(unsigned int, TArray<FString> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(FString));
    return &Array(Index);
}

#include "player_profile_class.h"
