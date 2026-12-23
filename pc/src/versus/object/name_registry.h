#ifndef VERSUS_OBJECT_NAME_REGISTRY_H
#define VERSUS_OBJECT_NAME_REGISTRY_H

#include "../core/name.h"
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_shrink_items.h"

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) INT __cdecl wcscmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);

#include "../core/name_table.h"

#include "../core/name.h"

FNameEntry *AllocateNameEntry(const TCHAR *Name, DWORD Index, DWORD Flags, FNameEntry *HashNext);

#endif
