// versus_app_text_calls.cpp -- the engine's names for the C runtime's text functions
#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Source);
}

// appStrcmp
INT appStrcmp(const TCHAR *A, const TCHAR *B)
{
    return wcscmp(A, B);
}

// appStricmp
INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

// appStrcpy
TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Source)
{
    return wcscpy(Dest, Source);
}
