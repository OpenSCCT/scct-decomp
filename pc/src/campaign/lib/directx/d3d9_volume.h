// d3d9_volume.h -- the volume of the public Direct3D 9 interface and the text of a device's creation
#ifndef CAMPAIGN_LIB_DIRECTX_D3D9_VOLUME_H
#define CAMPAIGN_LIB_DIRECTX_D3D9_VOLUME_H

#include "d3d9_box.h"
#include "d3d9_device.h"

struct D3DVOLUME_DESC {
    D3DFORMAT Format;
    D3DRESOURCETYPE Type;
    DWORD Usage;
    D3DPOOL Pool;
    UINT Width;
    UINT Height;
    UINT Depth;
};

struct D3DDEVICE_CREATION_PARAMETERS {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    HWND hFocusWindow;
    DWORD BehaviorFlags;
};

struct IDirect3DVolume9 : public IUnknown {
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice9 **Device) = 0;
    virtual HRESULT __stdcall SetPrivateData(const GUID &Guid, const void *Data, DWORD Size,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall GetPrivateData(const GUID &Guid, void *Data, DWORD *Size) = 0;
    virtual HRESULT __stdcall FreePrivateData(const GUID &Guid) = 0;
    virtual HRESULT __stdcall GetContainer(const GUID &InterfaceId, void **Container) = 0;
    virtual HRESULT __stdcall GetDesc(D3DVOLUME_DESC *Desc) = 0;
    virtual HRESULT __stdcall LockBox(D3DLOCKED_BOX *LockedVolume, const D3DBOX *Box,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall UnlockBox() = 0;
};

#endif
