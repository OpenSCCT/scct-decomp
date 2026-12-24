// ddraw7.h -- the part of DirectDraw 7 that tells the size of the video memory
//
// Slot order, constants and structures are the public DirectDraw 7 interface.
#ifndef CAMPAIGN_LIB_DIRECTX_DDRAW7_H
#define CAMPAIGN_LIB_DIRECTX_DDRAW7_H

#include "../../core/windows_com.h"
#include "../../core/windows_types.h"

#define DDSCAPS_TEXTURE 0x1000
#define DDSCAPS_VIDEOMEMORY 0x4000
#define DDSCAPS_LOCALVIDMEM 0x10000000
#define DDSCAPS_NONLOCALVIDMEM 0x20000000

struct DDSCAPS2 {
    DWORD dwCaps;
    DWORD dwCaps2;
    DWORD dwCaps3;
    DWORD dwCaps4;
};

struct IDirectDraw7 : public IUnknown {
    virtual HRESULT __stdcall Compact() = 0;
    virtual HRESULT __stdcall CreateClipper(DWORD Flags, void **Clipper, IUnknown *Outer) = 0;
    virtual HRESULT __stdcall CreatePalette(DWORD Flags, void *Entries, void **Palette, IUnknown *Outer) = 0;
    virtual HRESULT __stdcall CreateSurface(void *Description, void **Surface, IUnknown *Outer) = 0;
    virtual HRESULT __stdcall DuplicateSurface(void *Surface, void **Copy) = 0;
    virtual HRESULT __stdcall EnumDisplayModes(DWORD Flags, void *Description, void *Context, void *Callback) = 0;
    virtual HRESULT __stdcall EnumSurfaces(DWORD Flags, void *Description, void *Context, void *Callback) = 0;
    virtual HRESULT __stdcall FlipToGDISurface() = 0;
    virtual HRESULT __stdcall GetCaps(void *DriverCaps, void *EmulationCaps) = 0;
    virtual HRESULT __stdcall GetDisplayMode(void *Description) = 0;
    virtual HRESULT __stdcall GetFourCCCodes(DWORD *Count, DWORD *Codes) = 0;
    virtual HRESULT __stdcall GetGDISurface(void **Surface) = 0;
    virtual HRESULT __stdcall GetMonitorFrequency(DWORD *Frequency) = 0;
    virtual HRESULT __stdcall GetScanLine(DWORD *Line) = 0;
    virtual HRESULT __stdcall GetVerticalBlankStatus(BOOL *Blank) = 0;
    virtual HRESULT __stdcall Initialize(void *Guid) = 0;
    virtual HRESULT __stdcall RestoreDisplayMode() = 0;
    virtual HRESULT __stdcall SetCooperativeLevel(void *Window, DWORD Flags) = 0;
    virtual HRESULT __stdcall SetDisplayMode(DWORD Width, DWORD Height, DWORD Bits, DWORD Rate, DWORD Flags) = 0;
    virtual HRESULT __stdcall WaitForVerticalBlank(DWORD Flags, void *Event) = 0;
    virtual HRESULT __stdcall GetAvailableVidMem(DDSCAPS2 *Caps, DWORD *Total, DWORD *Free) = 0;
};

extern "C" const GUID IID_IDirectDraw7;      // 0x1115d5b0
extern "C" HRESULT __stdcall DirectDrawCreateEx(void *Guid, void **DirectDraw, const GUID &Interface, IUnknown *Outer);

#endif // CAMPAIGN_LIB_DIRECTX_DDRAW7_H
