// url_layout.h -- FURL and the array and string classes it is made of
#ifndef VERSUS_ENGINE_URL_LAYOUT_H
#define VERSUS_ENGINE_URL_LAYOUT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "url_copy.h"
#include "url_destroy.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B, unsigned int Count);
}

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

#endif // VERSUS_URL_LAYOUT_H
