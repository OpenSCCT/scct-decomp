// settings.cpp -- D3DX: what the registry and the processor allow the library

#include "settings.h"
#include <mmintrin.h>
#include "../../core/windows_types.h"

extern "C" {
__declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO *info);
__declspec(dllimport) LONG __stdcall RegOpenKeyA(HKEY key, LPCSTR subkey, PHKEY result);
__declspec(dllimport) LONG __stdcall RegQueryValueExA(
    HKEY key, LPCSTR name, LPDWORD reserved, LPDWORD type, LPBYTE data, LPDWORD size);
__declspec(dllimport) LONG __stdcall RegCloseKey(HKEY key);
}

// Whether MMX may be used; -1 until the first question
static int isMMX = -1;

int _asm_isMMX();

// isMMXprocessor: whether the processor has MMX and the registry does not forbid it. The name is that of the
// same D3DX function in Versus.
int isMMXprocessor()
{
    HKEY key;
    if (RegOpenKeyA(HKEY_LOCAL_MACHINE, "Software\\Microsoft\\Direct3D", &key) == ERROR_SUCCESS) {
        DWORD type, disable;
        DWORD size = sizeof(disable);
        if (RegQueryValueExA(key, "DisableMMX", 0, &type,
                            reinterpret_cast<LPBYTE>(&disable), &size) == ERROR_SUCCESS
            && type == REG_DWORD && disable) {
            RegCloseKey(key);
            isMMX = 0;
            return 0;
        }
        RegCloseKey(key);
    }

    if (isMMX < 0) {
        SYSTEM_INFO info;
        isMMX = 0;
        GetSystemInfo(&info);
        if (info.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_INTEL
            && info.wProcessorLevel >= 5 && _asm_isMMX()) {
            _mm_empty();
            isMMX = 1;
        }
    }
    return isMMX;
}
