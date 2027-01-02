// math_cpu_control.cpp -- D3DX 9: chooses the math routines for the processor

#include "fast_table.h"
#include "settings.h"

extern "C" {
__declspec(dllimport) LONG __stdcall RegOpenKeyA(HKEY key, LPCSTR subkey, PHKEY result);
__declspec(dllimport) LONG __stdcall RegQueryValueExA(
    HKEY key, LPCSTR name, LPDWORD reserved, LPDWORD type, LPBYTE data, LPDWORD size);
__declspec(dllimport) LONG __stdcall RegCloseKey(HKEY key);
__declspec(dllimport) BOOL __stdcall IsProcessorFeaturePresent(DWORD feature);
}

enum {
    PF_XMMI_INSTRUCTIONS_AVAILABLE = 6,
    PF_3DNOW_INSTRUCTIONS_AVAILABLE = 7,
    PF_XMMI64_INSTRUCTIONS_AVAILABLE = 10
};

enum {
    PROCESSOR_HAS_SSE = 4,
    PROCESSOR_HAS_SSE2 = 8
};

extern D3DX_CPU_OPTIMIZATION g_CpuOptimization;

void __stdcall x86_D3DXInitFastTable(D3DXFASTTABLE *table);
void __cdecl x3d_D3DXInitFastTable(D3DXFASTTABLE *table);
void __cdecl sse_D3DXInitFastTable(D3DXFASTTABLE *table);
void __cdecl sse2_D3DXInitFastTable(D3DXFASTTABLE *table);
DWORD IsIntelSSEProcessor();

// GetD3DRegValue: reads a value of a certain type from the Direct3D key of the registry. The name is that of the
// same D3DX function in Versus.
BOOL GetD3DRegValue(DWORD expectedType, LPSTR name, LPVOID data, DWORD size)
{
    HKEY key = 0;

    if (RegOpenKeyA(HKEY_LOCAL_MACHINE, "Software\\Microsoft\\Direct3D", &key) == ERROR_SUCCESS) {
        DWORD type;
        LONG result = RegQueryValueExA(key, name, 0, &type, (LPBYTE)data, &size);
        RegCloseKey(key);
        if (result == ERROR_SUCCESS && type == expectedType)
            return 1;
    }
    return 0;
}

// D3DXIsProcessorFeaturePresent: asks the processor itself about SSE2, the system about the rest. The name is
// that of the same inline function in Versus.
static inline BOOL D3DXIsProcessorFeaturePresent(UINT feature)
{
    switch (feature) {
    case PF_XMMI64_INSTRUCTIONS_AVAILABLE:
        return IsIntelSSEProcessor() & PROCESSOR_HAS_SSE2;
    default:
        return IsProcessorFeaturePresent(feature);
    }
}

// D3DXCpuOptimizations: fills the function table with the fastest routines, or with the scalar ones. The
// registry can forbid them: 1 all of them, 2 those with 3DNow!.
extern "C" D3DX_CPU_OPTIMIZATION __stdcall D3DXCpuOptimizations(BOOL enable)
{
    if (!enable) {
        g_CpuOptimization = D3DX_OPTIMIZATION_UNSELECTED;
        g_D3DXFastTable = g_D3DXFastTableC;
    } else if (g_CpuOptimization == D3DX_OPTIMIZATION_UNSELECTED) {
        g_CpuOptimization = D3DX_NO_OPTIMIZATION;
        g_D3DXFastTable = g_D3DXFastTableC;
        x86_D3DXInitFastTable(&g_D3DXFastTable);

        DWORD disabled;
        if (!GetD3DRegValue(REG_DWORD, "DisablePSGP", &disabled, sizeof(disabled)))
            disabled = 0;
        DWORD disabledHere;
        if (GetD3DRegValue(REG_DWORD, "DisableD3DXPSGP", &disabledHere, sizeof(disabledHere)))
            disabled = disabledHere;

        if (disabled != 1) {
            if (disabled != 2 && D3DXIsProcessorFeaturePresent(PF_3DNOW_INSTRUCTIONS_AVAILABLE)) {
                x3d_D3DXInitFastTable(&g_D3DXFastTable);
                g_CpuOptimization = D3DX_3DNOW_OPTIMIZATION;
            } else if (D3DXIsProcessorFeaturePresent(PF_XMMI64_INSTRUCTIONS_AVAILABLE)) {
                sse2_D3DXInitFastTable(&g_D3DXFastTable);
                g_CpuOptimization = D3DX_SSE2_OPTIMIZATION;
            } else if (D3DXIsProcessorFeaturePresent(PF_XMMI_INSTRUCTIONS_AVAILABLE)) {
                sse_D3DXInitFastTable(&g_D3DXFastTable);
                g_CpuOptimization = D3DX_SSE_OPTIMIZATION;
            }
        }
    }
    return g_CpuOptimization;
}
