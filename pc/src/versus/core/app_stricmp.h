// app_stricmp.h -- the comparison of two texts without regard to case
#ifndef VERSUS_CORE_APP_STRICMP_H
#define VERSUS_CORE_APP_STRICMP_H

#include "../../unreal_types.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

#endif
