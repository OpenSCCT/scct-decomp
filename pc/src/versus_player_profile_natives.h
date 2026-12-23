// versus_player_profile_natives.h -- a player's saved settings and keyboard configurations
//
// Members and natives of SBase.SPlayerProfile come from the retail script class.
#pragma once
#include "versus_core_natives.h"
#include "versus_profile_directory.h"
#include "versus_core_file_manager.h"

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
double __cdecl pow(double Base, double Exponent);
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

#include "versus_player_profile_class.h"
