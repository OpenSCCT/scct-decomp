// surface_lock.h -- D3DX 9: gives the pixels of a surface or a volume to a copy
//
// All names are invented.
#ifndef CAMPAIGN_LIB_D3DX_SURFACE_LOCK_H
#define CAMPAIGN_LIB_D3DX_SURFACE_LOCK_H

#include "../directx/d3d9_volume.h"
#include "../win32/user32.h"
#include "pixel_codec.h"

// The flags of Lock: the pixels are only read, they go through a copy in system memory, the whole surface may
// be thrown away.
#define D3DX_LOCK_READONLY 1
#define D3DX_LOCK_COPY 0x10000
#define D3DX_LOCK_DISCARD 0x20000

class CD3DXSurfaceLock {
public:
    CD3DXSurfaceLock();
    ~CD3DXSurfaceLock();

    HRESULT Lock(D3DX_BLT *blt, IDirect3DSurface9 *surface, const PALETTEENTRY *palette, const RECT *rect,
                 DWORD colorKey, DWORD flags);
    HRESULT Unlock();

    DWORD m_flags;
    IDirect3DSurface9 *m_surface;
    IDirect3DSurface9 *m_copy;
    IDirect3DTexture9 *m_copyTexture;
    IDirect3DDevice9 *m_device;
};

class CD3DXVolumeLock {
public:
    CD3DXVolumeLock();
    ~CD3DXVolumeLock();

    HRESULT Lock(D3DX_BLT *blt, IDirect3DVolume9 *volume, const PALETTEENTRY *palette, const D3DBOX *box,
                 DWORD colorKey, DWORD flags);
    HRESULT Unlock();

    IDirect3DVolume9 *m_volume;
};

#endif
