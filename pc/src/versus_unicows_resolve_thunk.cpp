// versus_unicows_resolve_thunk.cpp -- Microsoft Layer for Unicode: binding of one thunk

#include "versus_unicows_resolve_private.h"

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
