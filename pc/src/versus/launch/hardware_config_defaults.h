// hardware_config_defaults.h -- Win32, DirectDraw 7, Direct3D 8 and config declarations
// used by the hardware probe at Versus file offset 0xb440
#ifndef VERSUS_LAUNCH_HARDWARE_CONFIG_DEFAULTS_H
#define VERSUS_LAUNCH_HARDWARE_CONFIG_DEFAULTS_H

#include "../../campaign_import_GUID.h"
#include "../core/config_cache.h"
#include "../core/timing.h"
#include "../core/windows_system_types.h"
#include "../lib/directx/directdraw.h"
#include "../lib/directx/d3d8_format.h"
#include "../lib/directx/d3d8_device.h"

#ifndef NULL
#define NULL 0
#endif
#define TEXT(s) L##s
#define MAXINT 0x7fffffff
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
#define FAILED(hr) ((HRESULT)(hr) < 0)

template <class T> inline T Min(const T A, const T B)
{
    return (A <= B) ? A : B;
}

extern "C" __declspec(dllimport) void __stdcall GlobalMemoryStatus(MEMORYSTATUS *lpBuffer);

// DirectDraw 7. Only the methods this unit calls carry their parameter lists.

struct IDirectDraw {
    virtual HRESULT __stdcall QueryInterface(const GUID &riid, void **ppvObject) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
};

extern "C" HRESULT __stdcall DirectDrawCreate(GUID *lpGUID, IDirectDraw **lplpDD,
    void *pUnkOuter);

// Direct3D 8. Only the methods this unit calls carry their parameter lists.
#define D3DADAPTER_DEFAULT 0
#define D3DDEVCAPS_HWTRANSFORMANDLIGHT 0x00010000

#endif // VERSUS_HARDWARE_CONFIG_DEFAULTS_H
