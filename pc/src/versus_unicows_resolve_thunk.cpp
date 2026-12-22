// versus_unicows_resolve_thunk.cpp -- Microsoft Layer for Unicode: binding of one thunk

#include "versus_unicows_resolve.h"

// The declarations below repeat versus_unicows_resolve_private.h without its volatile platform state:
// retail stores the state here and jumps on without reading it back.
typedef struct UnicowsMemoryBasicInformation {
    void *BaseAddress;
    void *AllocationBase;
    unsigned long AllocationProtect;
    unsigned long RegionSize;
    unsigned long State;
    unsigned long Protect;
    unsigned long Type;
} UnicowsMemoryBasicInformation;

typedef struct UnicowsModuleCache {
    const char *Name;
    void *Handle;
} UnicowsModuleCache;

typedef void *(__stdcall *UnicowsLoadLibraryA)(const char *);
typedef int (__stdcall *UnicowsFreeLibrary)(void *);
typedef long (__stdcall *UnicowsInterlockedExchange)(long *, long);
typedef unsigned long (__stdcall *UnicowsGetVersion)(void);
typedef unsigned long (__stdcall *UnicowsVirtualQuery)(const void *, UnicowsMemoryBasicInformation *,
                                                       unsigned long);
typedef int (__stdcall *UnicowsFlushInstructionCache)(void *, const void *, unsigned long);

extern "C" {
extern UnicowsLoadLibraryA g_unicowsLoadLibraryA;
extern UnicowsFreeLibrary g_unicowsFreeLibrary;
extern UnicowsInterlockedExchange g_unicowsInterlockedExchange;
extern UnicowsGetVersion g_unicowsGetVersion;
extern UnicowsVirtualQuery g_unicowsVirtualQuery;
extern UnicowsFlushInstructionCache g_unicowsFlushInstructionCache;
extern UnicowsModuleCache g_unicowsModuleCache[];
extern unsigned long g_unicowsPlatformState;
extern void *unk_374c84;

void *LoadGodot(void);
int __cdecl strcmp(const char *, const char *);
}
#pragma intrinsic(strcmp)

/*
================
ResolveThunk
================
*/
void __stdcall ResolveThunk(const char *moduleName, const char *functionName, void *slot,
                            UnicowsEntry overrideEntry, UnicowsEntry fallback)
{
    enum {
        UNICOWS_WINDOWS_NT = 1,
        UNICOWS_WINDOWS_9X = 2
    };

    UnicowsInterlockedExchange exchange = g_unicowsInterlockedExchange;
    UnicowsEntry function = 0;
    int i = 1;

    if (g_unicowsPlatformState == 0) {
        if (g_unicowsGetVersion() < 0x80000000) {
            g_unicowsPlatformState = UNICOWS_WINDOWS_NT;
        } else {
            g_unicowsPlatformState = UNICOWS_WINDOWS_9X;
        }
    }

    if (g_unicowsPlatformState == UNICOWS_WINDOWS_NT) {
        if (unk_374c84 == 0) {
            UnicowsMemoryBasicInformation information;

            g_unicowsVirtualQuery((const void *)ResolveThunk, &information, sizeof(information));
            unk_374c84 = information.AllocationBase;
        }

        for (i = 1; g_unicowsModuleCache[i].Name != 0; ++i) {
            if (strcmp(moduleName, g_unicowsModuleCache[i].Name) == 0) {
                if (g_unicowsModuleCache[i].Handle == 0) {
                    void *module = g_unicowsLoadLibraryA(moduleName);
                    if (exchange((long *)&g_unicowsModuleCache[i].Handle,
                                                     (long)module) != 0) {
                        g_unicowsFreeLibrary(module);
                    }
                }
                function = (UnicowsEntry)GetProcAddressInternal(g_unicowsModuleCache[i].Handle, functionName);
                break;
            }
        }
    } else {
        if (overrideEntry != 0) {
            function = overrideEntry;
        } else {
            if (g_unicowsModuleCache[0].Handle == 0) {
                void *module = LoadGodot();
                if (module != 0
                    && exchange((long *)&g_unicowsModuleCache[0].Handle,
                                                    (long)module) != 0) {
                    g_unicowsFreeLibrary(module);
                }
            }
            if (g_unicowsModuleCache[0].Handle != 0) {
                function = (UnicowsEntry)GetProcAddressInternal(g_unicowsModuleCache[0].Handle, functionName);
            }
        }
    }

    if (function != 0) {
        exchange((long *)slot, (long)function);
    } else {
        exchange((long *)slot, (long)fallback);
    }
    g_unicowsFlushInstructionCache(unk_374c84, slot, sizeof(UnicowsEntry));
}
