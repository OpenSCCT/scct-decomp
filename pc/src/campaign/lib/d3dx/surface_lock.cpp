// surface_lock.cpp -- D3DX 9: gives the pixels of a surface or a volume to a copy
//
// All names are invented.
#include "surface_lock.h"
#include "d3dx_error.h"
#include "debug_mute.h"
#include "pixel_formats.h"

#include <string.h>

#define D3DLOCK_NOSYSLOCK 0x800

extern "C" const GUID IID_IDirect3DTexture9;          // 0x11162b2c
extern "C" const GUID IID_IDirect3DVolumeTexture9;    // 0x11162b0c

// CD3DXSurfaceLock::CD3DXSurfaceLock: starts without a surface.
CD3DXSurfaceLock::CD3DXSurfaceLock()
{
    m_flags = 0;
    m_surface = 0;
    m_copy = 0;
    m_copyTexture = 0;
    m_device = 0;
}

// CopySurface: copies all rows of a surface to one of the same format and size.
HRESULT __stdcall CopySurface(IDirect3DSurface9 *source, IDirect3DSurface9 *dest)
{
    D3DSURFACE_DESC desc;
    source->GetDesc(&desc);

    D3DLOCKED_RECT from;
    HRESULT hr = source->LockRect(&from, 0, 0);
    if (FAILED(hr)) {
        return hr;
    }

    D3DLOCKED_RECT to;
    hr = dest->LockRect(&to, 0, 0);
    if (FAILED(hr)) {
        source->UnlockRect();
        return hr;
    }

    switch (desc.Format) {
    case D3DFMT_DXT1:
    case D3DFMT_DXT2:
    case D3DFMT_DXT3:
    case D3DFMT_DXT4:
    case D3DFMT_DXT5:
        desc.Height = (desc.Height + 3) >> 2;
        break;
    }

    UINT bytes = to.Pitch < from.Pitch ? to.Pitch : from.Pitch;
    BYTE *sourceRow = (BYTE *)from.pBits;
    BYTE *destRow = (BYTE *)to.pBits;
    for (UINT row = 0; row < desc.Height; row++) {
        memcpy(destRow, sourceRow, bytes);
        sourceRow += from.Pitch;
        destRow += to.Pitch;
    }

    dest->UnlockRect();
    source->UnlockRect();
    return S_OK;
}

// CD3DXSurfaceLock::Unlock: gives the pixels back, copied to the surface where they were changed in a copy.
HRESULT CD3DXSurfaceLock::Unlock()
{
    if (m_copy) {
        m_copy->UnlockRect();
    } else if (m_surface) {
        m_surface->UnlockRect();
    }

    if (m_surface && m_copy && m_device && !(m_flags & D3DX_LOCK_READONLY)) {
        MuteDirect3D(1);
        HRESULT hr = m_device->UpdateSurface(m_copy, 0, m_surface, 0);
        MuteDirect3D(0);
        if (FAILED(hr)) {
            MuteDirect3D(1);
            CopySurface(m_copy, m_surface);
            MuteDirect3D(0);
        }
    }

    if (m_copy) {
        m_copy->Release();
        m_copy = 0;
    }
    if (m_copyTexture) {
        m_copyTexture->Release();
        m_copyTexture = 0;
    }
    if (m_device) {
        m_device->Release();
        m_device = 0;
    }
    if (m_surface) {
        m_surface->Release();
        m_surface = 0;
    }
    return S_OK;
}

// CD3DXVolumeLock::CD3DXVolumeLock: starts without a volume.
CD3DXVolumeLock::CD3DXVolumeLock()
{
    m_volume = 0;
}

// CD3DXVolumeLock::Unlock: gives the pixels back.
HRESULT CD3DXVolumeLock::Unlock()
{
    if (m_volume) {
        m_volume->UnlockBox();
        if (m_volume) {
            m_volume->Release();
            m_volume = 0;
        }
    }
    return S_OK;
}

// CD3DXSurfaceLock::~CD3DXSurfaceLock: gives the pixels back.
CD3DXSurfaceLock::~CD3DXSurfaceLock()
{
    Unlock();
}

// CD3DXSurfaceLock::Lock: describes a rectangle of a surface as one side of a copy. A surface that cannot be
// locked goes through a copy in system memory.
HRESULT CD3DXSurfaceLock::Lock(D3DX_BLT *blt, IDirect3DSurface9 *surface,
                               const PALETTEENTRY *palette, const RECT *rect, DWORD colorKey,
                               DWORD flags)
{
    Unlock();

    D3DSURFACE_DESC desc;
    surface->GetDesc(&desc);

    RECT locked;
    BOOL partial;
    BOOL discard;
    if (rect) {
        locked = *rect;
        if (locked.left < 0 || (UINT)locked.right > desc.Width || locked.left > locked.right
            || locked.top < 0 || (UINT)locked.bottom > desc.Height || locked.top > locked.bottom) {
            return D3DERR_INVALIDCALL;
        }
        partial = locked.left != 0 || locked.right != (LONG)desc.Width || locked.top != 0
                      || locked.bottom != (LONG)desc.Height;
        discard = !(flags & D3DX_LOCK_READONLY) && !partial;
    } else {
        locked.left = 0;
        locked.top = 0;
        locked.right = desc.Width;
        locked.bottom = desc.Height;
        partial = 0;
        discard = !(flags & D3DX_LOCK_READONLY);
    }

    BOOL copied = flags & D3DX_LOCK_COPY;
    IDirect3DSurface9 *target;
    IDirect3DTexture9 *texture;
    HRESULT hr;

    if (copied) {
        UINT width = desc.Width;
        UINT height = desc.Height;
        UINT level = 0;
        switch (desc.Format) {
        case D3DFMT_DXT1:
        case D3DFMT_DXT2:
        case D3DFMT_DXT3:
        case D3DFMT_DXT4:
        case D3DFMT_DXT5:
            while (((width | height) << level) & 3) {
                level++;
            }
            break;
        }

        surface->GetDevice(&m_device);
        D3DPOOL pool = desc.Pool == D3DPOOL_SCRATCH ? D3DPOOL_SCRATCH : D3DPOOL_SYSTEMMEM;
        if (
            FAILED(hr = m_device->CreateTexture(width << level, height << level, level + 1, 0, desc.Format,
                                                pool, &m_copyTexture, 0))
            || FAILED(hr = m_copyTexture->GetSurfaceLevel(level, &m_copy))) {
            if (m_copy) {
                m_copy->Release();
                m_copy = 0;
            }
            if (m_copyTexture) {
                m_copyTexture->Release();
                m_copyTexture = 0;
            }
            if (m_device) {
                m_device->Release();
                m_device = 0;
            }
            return hr;
        }

        if (!discard) {
            IDirect3DSurface9 *renderTarget = 0;
            MuteDirect3D(1);
            hr = CopySurface(surface, m_copy);
            MuteDirect3D(0);
            if (FAILED(hr)) {
                if (
                    level != 0 || FAILED(hr = m_device->CreateRenderTarget(width, height, desc.Format, D3DMULTISAMPLE_NONE, 0, 1, &renderTarget,
                                                  0))) {
                    if (m_copy) {
                        m_copy->Release();
                        m_copy = 0;
                    }
                    if (m_copyTexture) {
                        m_copyTexture->Release();
                        m_copyTexture = 0;
                    }
                    if (m_device) {
                        m_device->Release();
                        m_device = 0;
                    }
                    return hr;
                }

                hr = m_device->StretchRect(surface, 0, renderTarget, 0, D3DTEXF_NONE);
                if (FAILED(hr)) {
                    renderTarget->Release();
                    if (m_copy) {
                        m_copy->Release();
                        m_copy = 0;
                    }
                    if (m_copyTexture) {
                        m_copyTexture->Release();
                        m_copyTexture = 0;
                    }
                    if (m_device) {
                        m_device->Release();
                        m_device = 0;
                    }
                    return hr;
                }

                hr = CopySurface(renderTarget, m_copy);
                renderTarget->Release();
                if (FAILED(hr)) {
                    if (m_copy) {
                        m_copy->Release();
                        m_copy = 0;
                    }
                    if (m_copyTexture) {
                        m_copyTexture->Release();
                        m_copyTexture = 0;
                    }
                    if (m_device) {
                        m_device->Release();
                        m_device = 0;
                    }
                    return hr;
                }
            }
        }
        target = m_copy;
    } else {
        target = surface;
    }

    DWORD lockFlags;
    if (flags & D3DX_LOCK_READONLY) {
        lockFlags = D3DLOCK_READONLY | D3DLOCK_NOSYSLOCK;
    } else {
        lockFlags = D3DLOCK_NOSYSLOCK;
    }
    if (discard && !copied && (desc.Usage & D3DUSAGE_DYNAMIC)) {
        if (flags & D3DX_LOCK_DISCARD) {
            lockFlags |= D3DLOCK_DISCARD;
            partial = 0;
        } else {
            MuteDirect3D(1);
            if (SUCCEEDED(surface->GetContainer(IID_IDirect3DTexture9, (void **)&texture))) {
                if (texture->GetLevelCount() == 1) {
                    lockFlags |= D3DLOCK_DISCARD;
                    partial = 0;
                }
                if (texture) {
                    texture->Release();
                    texture = 0;
                }
            }
            MuteDirect3D(0);
        }
    }

    RECT aligned;
    if (partial) {
        switch (desc.Format) {
        case D3DFMT_DXT1:
        case D3DFMT_DXT2:
        case D3DFMT_DXT3:
        case D3DFMT_DXT4:
        case D3DFMT_DXT5:
            aligned.left = locked.left & ~3;
            aligned.right = (locked.right + 3) & ~3;
            aligned.top = locked.top & ~3;
            aligned.bottom = (locked.bottom + 3) & ~3;
            if ((UINT)aligned.right > desc.Width) {
                aligned.right = desc.Width;
            }
            if ((UINT)aligned.bottom > desc.Height) {
                aligned.bottom = desc.Height;
            }
            partial = aligned.left != 0 || aligned.right != (LONG)desc.Width || aligned.top != 0
                      || aligned.bottom != (LONG)desc.Height;
            break;
        case D3DFMT_UYVY:
        case D3DFMT_YUY2:
        case D3DFMT_R8G8_B8G8:
        case D3DFMT_G8R8_G8B8:
            aligned.left = locked.left & ~1;
            aligned.right = (locked.right + 1) & ~1;
            aligned.top = locked.top;
            aligned.bottom = locked.bottom;
            if ((UINT)aligned.right > desc.Width) {
                aligned.right = desc.Width;
            }
            partial = aligned.left != 0 || aligned.right != (LONG)desc.Width || aligned.top != 0
                      || aligned.bottom != (LONG)desc.Height;
            break;
        default:
            aligned = locked;
            break;
        }
    }

    D3DLOCKED_RECT pixels;
    if (!copied) {
        MuteDirect3D(1);
        hr = target->LockRect(&pixels, partial ? &aligned : 0, lockFlags);
        MuteDirect3D(0);
        if (FAILED(hr)) {
            return Lock(blt, surface, palette, rect, colorKey, flags | D3DX_LOCK_COPY);
        }
    } else {
        hr = target->LockRect(&pixels, partial ? &aligned : 0, lockFlags);
        if (FAILED(hr)) {
            return hr;
        }
    }

    if (partial) {
        locked.left -= aligned.left;
        locked.right -= aligned.left;
        locked.top -= aligned.top;
        locked.bottom -= aligned.top;
    }

    blt->data = (BYTE *)pixels.pBits;
    blt->format = desc.Format;
    blt->rowPitch = pixels.Pitch;
    blt->slicePitch = 0;
    blt->size.Left = 0;
    blt->size.Top = 0;
    blt->size.Right = desc.Width;
    blt->size.Bottom = desc.Height;
    blt->size.Front = 0;
    blt->size.Back = 1;
    *(RECT *)&blt->box = locked;
    blt->box.Front = 0;
    blt->box.Back = 1;
    blt->dither = 1;
    blt->gammaEncoded = 0;
    blt->colorKey = colorKey;
    blt->palette = palette;

    m_surface = surface;
    m_flags = flags;
    surface->AddRef();
    return S_OK;
}

// CD3DXVolumeLock::~CD3DXVolumeLock: gives the pixels back.
CD3DXVolumeLock::~CD3DXVolumeLock()
{
    Unlock();
}

// CD3DXVolumeLock::Lock: describes a box of a volume as one side of a copy.
HRESULT CD3DXVolumeLock::Lock(D3DX_BLT *blt, IDirect3DVolume9 *volume, const PALETTEENTRY *palette,
                              const D3DBOX *box, DWORD colorKey, DWORD flags)
{
    if (m_volume) {
        Unlock();
    }

    D3DVOLUME_DESC desc;
    volume->GetDesc(&desc);

    D3DBOX locked;
    BOOL partial;
    BOOL discard;
    IDirect3DVolumeTexture9 *texture;
    if (box) {
        locked = *box;
        if (locked.Right > desc.Width || locked.Left > locked.Right || locked.Bottom > desc.Height
            || locked.Top > locked.Bottom || locked.Back > desc.Depth || locked.Front > locked.Back) {
            return D3DERR_INVALIDCALL;
        }
        partial = locked.Left != 0 || locked.Right != desc.Width || locked.Top != 0
                      || locked.Bottom != desc.Height || locked.Front != 0 || locked.Back != desc.Depth;
        discard = !(flags & D3DX_LOCK_READONLY) && !partial;
    } else {
        locked.Left = 0;
        locked.Top = 0;
        locked.Right = desc.Width;
        locked.Bottom = desc.Height;
        locked.Front = 0;
        locked.Back = desc.Depth;
        partial = 0;
        discard = !(flags & D3DX_LOCK_READONLY);
    }

    if (desc.Pool == D3DPOOL_DEFAULT && !(desc.Usage & D3DUSAGE_DYNAMIC)) {
        return D3DERR_INVALIDCALL;
    }

    DWORD lockFlags;
    if (flags & D3DX_LOCK_READONLY) {
        lockFlags = D3DLOCK_READONLY | D3DLOCK_NOSYSLOCK;
    } else {
        lockFlags = D3DLOCK_NOSYSLOCK;
    }
    if (discard && (desc.Usage & D3DUSAGE_DYNAMIC)) {
        if (flags & D3DX_LOCK_DISCARD) {
            lockFlags |= D3DLOCK_DISCARD;
            partial = 0;
        } else {
            MuteDirect3D(1);
            if (SUCCEEDED(volume->GetContainer(IID_IDirect3DVolumeTexture9, (void **)&texture))) {
                if (texture->GetLevelCount() == 1) {
                    lockFlags |= D3DLOCK_DISCARD;
                    partial = 0;
                }
                if (texture) {
                    texture->Release();
                    texture = 0;
                }
            }
            MuteDirect3D(0);
        }
    }

    D3DBOX aligned;
    if (partial) {
        switch (desc.Format) {
        case D3DFMT_DXT1:
        case D3DFMT_DXT2:
        case D3DFMT_DXT3:
        case D3DFMT_DXT4:
        case D3DFMT_DXT5:
            aligned.Left = locked.Left & ~3;
            aligned.Right = (locked.Right + 3) & ~3;
            aligned.Top = locked.Top & ~3;
            aligned.Bottom = (locked.Bottom + 3) & ~3;
            aligned.Front = locked.Front;
            aligned.Back = locked.Back;
            if (aligned.Right > desc.Width) {
                aligned.Right = desc.Width;
            }
            if (aligned.Bottom > desc.Height) {
                aligned.Bottom = desc.Height;
            }
            partial = aligned.Left != 0 || aligned.Right != desc.Width || aligned.Top != 0
                      || aligned.Bottom != desc.Height || aligned.Front != 0 || aligned.Back != desc.Depth;
            break;
        case D3DFMT_UYVY:
        case D3DFMT_YUY2:
        case D3DFMT_R8G8_B8G8:
        case D3DFMT_G8R8_G8B8:
            aligned.Left = locked.Left & ~1;
            aligned.Right = (locked.Right + 1) & ~1;
            aligned.Top = locked.Top;
            aligned.Bottom = locked.Bottom;
            aligned.Front = locked.Front;
            aligned.Back = locked.Back;
            if (aligned.Right > desc.Width) {
                aligned.Right = desc.Width;
            }
            partial = aligned.Left != 0 || aligned.Right != desc.Width || aligned.Top != 0
                      || aligned.Bottom != desc.Height || aligned.Front != 0 || aligned.Back != desc.Depth;
            break;
        default:
            aligned = locked;
            break;
        }
    }

    D3DLOCKED_BOX pixels;
    HRESULT hr;
    if (!partial) {
        hr = volume->LockBox(&pixels, 0, lockFlags);
        if (FAILED(hr)) {
            return hr;
        }
    } else {
        hr = volume->LockBox(&pixels, &aligned, lockFlags);
        if (FAILED(hr)) {
            return hr;
        }
        locked.Left -= aligned.Left;
        locked.Right -= aligned.Left;
        locked.Top -= aligned.Top;
        locked.Bottom -= aligned.Top;
        locked.Front -= aligned.Front;
        locked.Back -= aligned.Front;
    }

    blt->data = (BYTE *)pixels.pBits;
    blt->format = desc.Format;
    blt->rowPitch = pixels.RowPitch;
    blt->slicePitch = pixels.SlicePitch;
    blt->size.Left = 0;
    blt->size.Top = 0;
    blt->size.Right = desc.Width;
    blt->size.Bottom = desc.Height;
    blt->size.Front = 0;
    blt->size.Back = desc.Depth;
    blt->box = locked;
    blt->dither = 1;
    blt->gammaEncoded = 0;
    blt->colorKey = colorKey;
    blt->palette = palette;

    m_volume = volume;
    volume->AddRef();
    return S_OK;
}
