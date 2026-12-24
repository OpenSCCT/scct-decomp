// debug_mute.cpp -- D3DX 9: keeps the debug runtime of Direct3D quiet, reads a setting of the registry
//
// The names are invented.
#include "debug_mute.h"
#include "../../core/windows_api.h"

typedef void (__cdecl *DebugSetMuteFunction)(BOOL mute);

extern "C" {
__declspec(dllimport) LONG __stdcall RegOpenKeyA(HKEY key, LPCSTR name, PHKEY result);
__declspec(dllimport) LONG __stdcall RegQueryValueExA(HKEY key, LPCSTR name, LPDWORD reserved, LPDWORD type,
                                                      LPBYTE data, LPDWORD size);
__declspec(dllimport) LONG __stdcall RegCloseKey(HKEY key);
__declspec(dllimport) HMODULE __stdcall GetModuleHandleA(LPCSTR name);
__declspec(dllimport) HMODULE __stdcall LoadLibraryA(LPCSTR name);
__declspec(dllimport) void *__stdcall GetProcAddress(HMODULE module, LPCSTR name);
}

extern DebugSetMuteFunction g_DebugSetMuteDebug;    // 0x1132910c
extern DebugSetMuteFunction g_DebugSetMute;         // 0x11329110
extern DWORD g_DoNotMute;                           // 0x111d6d94, starts as -1

// ReadDirect3DSetting: reads a value of a certain type from the Direct3D key of the registry.
BOOL __stdcall ReadDirect3DSetting(DWORD type, LPCSTR name, void *data, DWORD size)
{
    HKEY key = 0;

    if (RegOpenKeyA(HKEY_LOCAL_MACHINE, "Software\\Microsoft\\Direct3D", &key) == ERROR_SUCCESS) {
        DWORD found;
        LONG result = RegQueryValueExA(key, name, 0, &found, (LPBYTE)data, &size);
        RegCloseKey(key);
        if (result == ERROR_SUCCESS && found == type) {
            return 1;
        }
    }
    return 0;
}

// MuteDirect3D: turns the messages of the loaded Direct3D runtimes off or on, unless the registry forbids it.
void __stdcall MuteDirect3D(BOOL mute)
{
    if (!g_DebugSetMute && !g_DebugSetMuteDebug) {
        if (GetModuleHandleA("d3d9.dll")) {
            HMODULE module = LoadLibraryA("d3d9.dll");
            if (module) {
                g_DebugSetMute = (DebugSetMuteFunction)GetProcAddress(module, "DebugSetMute");
            }
        }
        if (GetModuleHandleA("d3d9d.dll")) {
            HMODULE module = LoadLibraryA("d3d9d.dll");
            if (module) {
                g_DebugSetMuteDebug = (DebugSetMuteFunction)GetProcAddress(module, "DebugSetMute");
            }
        }
    }

    if (g_DoNotMute == (DWORD)-1) {
        if (!ReadDirect3DSetting(REG_DWORD, "D3DXDoNotMute", &g_DoNotMute, sizeof(g_DoNotMute))) {
            g_DoNotMute = 0;
        }
        if (g_DoNotMute) {
            g_DoNotMute = 1;
        }
    }

    if (!g_DoNotMute) {
        if (g_DebugSetMute) {
            g_DebugSetMute(mute);
        }
        if (g_DebugSetMuteDebug) {
            g_DebugSetMuteDebug(mute);
        }
    }
}
