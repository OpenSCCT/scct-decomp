// image_loading.cpp -- D3DX 9: images from files, resources and memory into surfaces and volumes
//
// The names are those of the public interface (surface_api.h).
#include "surface_api.h"
#include "d3dx_error.h"
#include "debug_mute.h"
#include "mapped_file.h"
#include "surface_lock.h"

#include <string.h>

// D3DXGetImageInfoFromFileA: describes the image from a file.
HRESULT __stdcall D3DXGetImageInfoFromFileA(LPCSTR name, D3DXIMAGE_INFO *info)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXGetImageInfoFromFileInMemory(file.m_data, file.m_size, info);
}

// D3DXGetImageInfoFromFileW: describes the image from a file with a wide name.
HRESULT __stdcall D3DXGetImageInfoFromFileW(LPCWSTR name, D3DXIMAGE_INFO *info)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXGetImageInfoFromFileInMemory(file.m_data, file.m_size, info);
}

// D3DXGetImageInfoFromResourceA: describes the image from a resource.
HRESULT __stdcall D3DXGetImageInfoFromResourceA(HMODULE module, LPCSTR name, D3DXIMAGE_INFO *info)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXGetImageInfoFromFileInMemory(resource.m_data, resource.m_size, info);
}

// D3DXGetImageInfoFromResourceW: describes the image from a resource with a wide name.
HRESULT __stdcall D3DXGetImageInfoFromResourceW(HMODULE module, LPCWSTR name, D3DXIMAGE_INFO *info)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXGetImageInfoFromFileInMemory(resource.m_data, resource.m_size, info);
}

// D3DXLoadSurfaceFromFileInMemory: fills a surface from an image in memory.
HRESULT __stdcall D3DXLoadSurfaceFromFileInMemory(IDirect3DSurface9 *dest,
                                                  const PALETTEENTRY *destPalette,
                                                  const RECT *destRect, const void *data, UINT size,
                                                  const RECT *sourceRect, DWORD filter,
                                                  D3DCOLOR colorKey, D3DXIMAGE_INFO *info)
{
    CD3DXImage image;

    if (!dest || !data || !size) {
        return D3DERR_INVALIDCALL;
    }

    HRESULT hr = image.Load(data, size, info, 1);
    if (FAILED(hr)) {
        return hr;
    }

    RECT rect;
    if (sourceRect) {
        rect = *sourceRect;
        if (
            rect.left < 0 || rect.right > (
                LONG)image.m_width || rect.left > rect.right || rect.top < 0
            || rect.bottom > (LONG)image.m_height || rect.top > rect.bottom) {
            return D3DERR_INVALIDCALL;
        }
    } else {
        rect = *(const RECT *)&image.m_box;
    }

    hr = D3DXLoadSurfaceFromMemory(dest, destPalette, destRect, image.m_data,
                                   (D3DFORMAT)image.m_format, image.m_rowPitch, image.m_palette,
                                   &rect, filter, colorKey);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// D3DXLoadSurfaceFromSurface: copies a surface, by the device where it can do the same.
HRESULT __stdcall D3DXLoadSurfaceFromSurface(IDirect3DSurface9 *dest,
                                             const PALETTEENTRY *destPalette, const RECT *destRect,
                                             IDirect3DSurface9 *source,
                                             const PALETTEENTRY *sourcePalette,
                                             const RECT *sourceRect, DWORD filter,
                                             D3DCOLOR colorKey)
{
    CD3DXSurfaceLock lock;

    if (!dest) {
        return D3DERR_INVALIDCALL;
    }
    if (!source) {
        return D3DERR_INVALIDCALL;
    }

    D3DSURFACE_DESC destDesc;
    D3DSURFACE_DESC sourceDesc;
    dest->GetDesc(&destDesc);
    source->GetDesc(&sourceDesc);

    if ((filter & 0xffff) != D3DX_FILTER_BOX && !colorKey
        && (destPalette == sourcePalette
            || (destPalette && sourcePalette
                && memcmp(destPalette, sourcePalette, 256 * sizeof(PALETTEENTRY)) == 0))) {
        RECT to;
        RECT from;
        if (destRect) {
            to = *destRect;
        } else {
            to.left = 0;
            to.top = 0;
            to.right = destDesc.Width;
            to.bottom = destDesc.Height;
        }
        if (sourceRect) {
            from = *sourceRect;
        } else {
            from.left = 0;
            from.top = 0;
            from.right = sourceDesc.Width;
            from.bottom = sourceDesc.Height;
        }

        if (to.right - to.left == from.right - from.left
            && to.bottom - to.top == from.bottom - from.top) {
            IDirect3DDevice9 *device;
            source->GetDevice(&device);
            MuteDirect3D(1);

            HRESULT copied = E_FAIL;
            if (destDesc.Pool == D3DPOOL_DEFAULT) {
                if (sourceDesc.Pool == D3DPOOL_DEFAULT) {
                    copied = device->StretchRect(source, &from, dest, &to, D3DTEXF_NONE);
                } else if (sourceDesc.Pool == D3DPOOL_SYSTEMMEM) {
                    copied = device->UpdateSurface(source, &from, dest, (const POINT *)&to);
                }
            }

            MuteDirect3D(0);
            device->Release();
            if (SUCCEEDED(copied)) {
                return S_OK;
            }
        }
    }

    D3DX_BLT blt;
    DWORD flags = D3DX_LOCK_READONLY;
    if (dest == source) {
        flags = D3DX_LOCK_READONLY | D3DX_LOCK_COPY;
    }
    HRESULT hr = lock.Lock(&blt, source, sourcePalette, sourceRect, 0, flags);
    if (FAILED(hr)) {
        return hr;
    }
    hr = D3DXLoadSurfaceFromMemory(dest, destPalette, destRect, blt.data, (D3DFORMAT)blt.format,
                                   blt.rowPitch, sourcePalette, (const RECT *)&blt.box, filter,
                                   colorKey);
    if (FAILED(hr)) {
        return hr;
    }

    if (sourceDesc.Pool == D3DPOOL_DEFAULT && destDesc.Pool != D3DPOOL_DEFAULT) {
        IDirect3DDevice9 *device;
        source->GetDevice(&device);
        hr = device->TestCooperativeLevel();
        device->Release();
        if (hr != S_OK) {
            return D3DERR_DEVICELOST;
        }
    }
    return S_OK;
}

// D3DXLoadVolumeFromFileInMemory: fills a volume from an image in memory.
HRESULT __stdcall D3DXLoadVolumeFromFileInMemory(IDirect3DVolume9 *dest,
                                                 const PALETTEENTRY *destPalette,
                                                 const D3DBOX *destBox, const void *data, UINT size,
                                                 const D3DBOX *sourceBox, DWORD filter,
                                                 D3DCOLOR colorKey, D3DXIMAGE_INFO *info)
{
    CD3DXImage image;

    if (!dest || !data || !size) {
        return D3DERR_INVALIDCALL;
    }

    HRESULT hr = image.Load(data, size, info, 1);
    if (FAILED(hr)) {
        return hr;
    }

    D3DBOX box;
    if (sourceBox) {
        box = *sourceBox;
        if (box.Right > image.m_width || box.Left > box.Right || box.Bottom > image.m_height
            || box.Top > box.Bottom || box.Back > image.m_depth || box.Front > box.Back) {
            return D3DERR_INVALIDCALL;
        }
    } else {
        box = image.m_box;
    }

    hr = D3DXLoadVolumeFromMemory(dest, destPalette, destBox, image.m_data,
                                  (D3DFORMAT)image.m_format, image.m_rowPitch, image.m_slicePitch,
                                  image.m_palette, &box, filter, colorKey);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// D3DXLoadVolumeFromVolume: copies a volume.
HRESULT __stdcall D3DXLoadVolumeFromVolume(IDirect3DVolume9 *dest, const PALETTEENTRY *destPalette,
                                           const D3DBOX *destBox, IDirect3DVolume9 *source,
                                           const PALETTEENTRY *sourcePalette,
                                           const D3DBOX *sourceBox, DWORD filter, D3DCOLOR colorKey)
{
    CD3DXVolumeLock lock;

    if (!dest) {
        return D3DERR_INVALIDCALL;
    }
    if (!source) {
        return D3DERR_INVALIDCALL;
    }

    D3DX_BLT blt;
    DWORD flags = D3DX_LOCK_READONLY;
    if (dest == source) {
        flags = D3DX_LOCK_READONLY | D3DX_LOCK_COPY;
    }
    HRESULT hr = lock.Lock(&blt, source, sourcePalette, sourceBox, 0, flags);
    if (FAILED(hr)) {
        return hr;
    }
    hr = D3DXLoadVolumeFromMemory(dest, destPalette, destBox, blt.data, (D3DFORMAT)blt.format,
                                  blt.rowPitch, blt.slicePitch, sourcePalette, &blt.box, filter,
                                  colorKey);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// D3DXLoadSurfaceFromFileA: fills a surface from a file.
HRESULT __stdcall D3DXLoadSurfaceFromFileA(IDirect3DSurface9 *dest, const PALETTEENTRY *destPalette,
                                           const RECT *destRect, LPCSTR name,
                                           const RECT *sourceRect, DWORD filter, D3DCOLOR colorKey,
                                           D3DXIMAGE_INFO *info)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXLoadSurfaceFromFileInMemory(dest, destPalette, destRect, file.m_data, file.m_size,
                                           sourceRect, filter, colorKey, info);
}

// D3DXLoadSurfaceFromFileW: fills a surface from a file with a wide name.
HRESULT __stdcall D3DXLoadSurfaceFromFileW(IDirect3DSurface9 *dest, const PALETTEENTRY *destPalette,
                                           const RECT *destRect, LPCWSTR name,
                                           const RECT *sourceRect, DWORD filter, D3DCOLOR colorKey,
                                           D3DXIMAGE_INFO *info)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXLoadSurfaceFromFileInMemory(dest, destPalette, destRect, file.m_data, file.m_size,
                                           sourceRect, filter, colorKey, info);
}

// D3DXLoadSurfaceFromResourceA: fills a surface from a resource.
HRESULT __stdcall D3DXLoadSurfaceFromResourceA(IDirect3DSurface9 *dest,
                                               const PALETTEENTRY *destPalette,
                                               const RECT *destRect, HMODULE module, LPCSTR name,
                                               const RECT *sourceRect, DWORD filter,
                                               D3DCOLOR colorKey, D3DXIMAGE_INFO *info)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXLoadSurfaceFromFileInMemory(dest, destPalette, destRect, resource.m_data,
                                           resource.m_size, sourceRect, filter, colorKey, info);
}

// D3DXLoadSurfaceFromResourceW: fills a surface from a resource with a wide name.
HRESULT __stdcall D3DXLoadSurfaceFromResourceW(IDirect3DSurface9 *dest,
                                               const PALETTEENTRY *destPalette,
                                               const RECT *destRect, HMODULE module, LPCWSTR name,
                                               const RECT *sourceRect, DWORD filter,
                                               D3DCOLOR colorKey, D3DXIMAGE_INFO *info)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXLoadSurfaceFromFileInMemory(dest, destPalette, destRect, resource.m_data,
                                           resource.m_size, sourceRect, filter, colorKey, info);
}

// D3DXLoadVolumeFromFileA: fills a volume from a file.
HRESULT __stdcall D3DXLoadVolumeFromFileA(IDirect3DVolume9 *dest, const PALETTEENTRY *destPalette,
                                          const D3DBOX *destBox, LPCSTR name,
                                          const D3DBOX *sourceBox, DWORD filter, D3DCOLOR colorKey,
                                          D3DXIMAGE_INFO *info)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXLoadVolumeFromFileInMemory(dest, destPalette, destBox, file.m_data, file.m_size,
                                          sourceBox, filter, colorKey, info);
}

// D3DXLoadVolumeFromFileW: fills a volume from a file with a wide name.
HRESULT __stdcall D3DXLoadVolumeFromFileW(IDirect3DVolume9 *dest, const PALETTEENTRY *destPalette,
                                          const D3DBOX *destBox, LPCWSTR name,
                                          const D3DBOX *sourceBox, DWORD filter, D3DCOLOR colorKey,
                                          D3DXIMAGE_INFO *info)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXLoadVolumeFromFileInMemory(dest, destPalette, destBox, file.m_data, file.m_size,
                                          sourceBox, filter, colorKey, info);
}

// D3DXLoadVolumeFromResourceA: fills a volume from a resource.
HRESULT __stdcall D3DXLoadVolumeFromResourceA(IDirect3DVolume9 *dest,
                                              const PALETTEENTRY *destPalette,
                                              const D3DBOX *destBox, HMODULE module, LPCSTR name,
                                              const D3DBOX *sourceBox, DWORD filter,
                                              D3DCOLOR colorKey, D3DXIMAGE_INFO *info)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXLoadVolumeFromFileInMemory(dest, destPalette, destBox, resource.m_data,
                                          resource.m_size, sourceBox, filter, colorKey, info);
}

// D3DXLoadVolumeFromResourceW: fills a volume from a resource with a wide name.
HRESULT __stdcall D3DXLoadVolumeFromResourceW(IDirect3DVolume9 *dest,
                                              const PALETTEENTRY *destPalette,
                                              const D3DBOX *destBox, HMODULE module, LPCWSTR name,
                                              const D3DBOX *sourceBox, DWORD filter,
                                              D3DCOLOR colorKey, D3DXIMAGE_INFO *info)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXLoadVolumeFromFileInMemory(dest, destPalette, destBox, resource.m_data,
                                          resource.m_size, sourceBox, filter, colorKey, info);
}
