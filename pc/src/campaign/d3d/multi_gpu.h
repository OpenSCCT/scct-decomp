// multi_gpu.h -- several graphics cards that take turns with the frames
#ifndef CAMPAIGN_D3D_MULTI_GPU_H
#define CAMPAIGN_D3D_MULTI_GPU_H

#include "../core/windows_types.h"
#include "../../unreal_types.h"

typedef INT (__stdcall *FARPROC)();
extern "C" {
__declspec(dllimport) HMODULE __stdcall LoadLibraryW(const TCHAR *Name);
__declspec(dllimport) BOOL __stdcall FreeLibrary(HMODULE Module);
__declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE Module, const ANSICHAR *Name);
}

// What the driver of a maker says about the graphics cards that work together. All names are invented.
class FD3DMultiGpu {
public:
    virtual ~FD3DMultiGpu() {}
    virtual INT GetCount() = 0;             // how many cards draw
    virtual bool Enable() = 0;              // whether they take turns with whole frames
};

// The driver of ATI.
class FD3DMultiGpuAti : public FD3DMultiGpu {
public:
    virtual INT GetCount();                 // 0x37f540
    virtual bool Enable();                  // 0x37f580
};

// The driver of nVidia: 0x18 bytes.
class FD3DMultiGpuNvidia : public FD3DMultiGpu {
public:
    HMODULE Module;                                             // 0x4
    bool Failed;                                                // 0x8
    INT (__cdecl *GetData)(INT Setting, INT *Value);            // 0xc: NvCplGetDataInt
    INT (__cdecl *SetData)(INT Setting, INT Value);             // 0x10: NvCplSetDataInt
    INT Mode;                                                   // 0x14

    FD3DMultiGpuNvidia();                                       // 0x3814c0
    virtual ~FD3DMultiGpuNvidia();
    virtual INT GetCount();                                     // 0x381580
    virtual bool Enable();                                      // 0x381600

    // Names invented.
    void Fail()
    {
        Failed = true;
        Mode = 0;
    }
};

#endif // CAMPAIGN_D3D_MULTI_GPU_H
