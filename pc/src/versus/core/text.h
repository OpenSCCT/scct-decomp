// text.h -- the engine core's basic types, with all of the string class
//
// The larger sibling of core/misc.h; it takes that header's place when included first.
#ifndef VERSUS_CORE_MISC_H
#define VERSUS_CORE_MISC_H

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "config_cache.h"
#include "core_globals.h"
#include "name.h"
#include "containers.h"
#include "array_empty_all_call.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) unsigned long __cdecl wcstoul(const TCHAR *Text, TCHAR **End, int Base);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned int Count);
}

enum { RF_Suppress = 0x1000 };

template <class T> inline T Clamp(const T Value, const T Low, const T High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

#include "name_table.h"
#include "output_device.h"

UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

#endif
