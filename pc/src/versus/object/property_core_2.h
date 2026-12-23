// property_core_2.h -- the core's types as the property windows use them
//
// Takes the place of core/base.h when included first: its arrays empty, search and destroy
// themselves in line, as the window code does, and the configuration cache shows its setters.
#ifndef VERSUS_CORE_BASE_H
#define VERSUS_CORE_BASE_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/config_cache.h"
#include "../core/core_globals.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/array_add_item.h"
#include "../core/array_find.h"
#include "../core/array_empty_all.h"
#include "../core/string_compare.h"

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

#include "../core/name_table.h"
#include "../core/output_device.h"

// One section of a configuration file: its keys may repeat.
class TMultiMap_FString {
public:
    void MultiFind(const FString &Key, TArray<FString> &Values);
};
class FConfigSection : public TMultiMap_FString {
};

UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

#endif
