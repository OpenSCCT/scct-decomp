// directdraw.h -- the DirectDraw interface that tells how much video memory there is
#ifndef VERSUS_LIB_DIRECTX_DIRECTDRAW_H
#define VERSUS_LIB_DIRECTX_DIRECTDRAW_H

#include "../../../unreal_types.h"
#include "../../core/windows_iunknown.h"

struct DDSCAPS2 {
    DWORD dwCaps;
    DWORD dwCaps2;
    DWORD dwCaps3;
    DWORD dwCaps4;
};

const DWORD DDSCAPS_OFFSCREENPLAIN = 0x00000040;
const DWORD DDSCAPS_TEXTURE = 0x00001000;
const DWORD DDSCAPS_3DDEVICE = 0x00002000;
const DWORD DDSCAPS_VIDEOMEMORY = 0x00004000;
const DWORD DDSCAPS_LOCALVIDMEM = 0x10000000;

struct IDirectDraw7 : public IUnknown {
    virtual HRESULT __stdcall Slot03() = 0;
    virtual HRESULT __stdcall Slot04() = 0;
    virtual HRESULT __stdcall Slot05() = 0;
    virtual HRESULT __stdcall Slot06() = 0;
    virtual HRESULT __stdcall Slot07() = 0;
    virtual HRESULT __stdcall Slot08() = 0;
    virtual HRESULT __stdcall Slot09() = 0;
    virtual HRESULT __stdcall Slot10() = 0;
    virtual HRESULT __stdcall Slot11() = 0;
    virtual HRESULT __stdcall Slot12() = 0;
    virtual HRESULT __stdcall Slot13() = 0;
    virtual HRESULT __stdcall Slot14() = 0;
    virtual HRESULT __stdcall Slot15() = 0;
    virtual HRESULT __stdcall Slot16() = 0;
    virtual HRESULT __stdcall Slot17() = 0;
    virtual HRESULT __stdcall Slot18() = 0;
    virtual HRESULT __stdcall Slot19() = 0;
    virtual HRESULT __stdcall Slot20() = 0;
    virtual HRESULT __stdcall Slot21() = 0;
    virtual HRESULT __stdcall Slot22() = 0;
    virtual HRESULT __stdcall GetAvailableVidMem(DDSCAPS2 *Caps, DWORD *Total, DWORD *Free) = 0;
};

extern "C" HRESULT __stdcall DirectDrawCreateEx(GUID *Guid, void **DirectDraw, REFIID Id,
                                                IUnknown *Outer);
extern "C" const GUID IID_IDirectDraw7;

#endif
