// surface_memory.cpp -- D3DX 9: pixels in memory into surfaces and volumes, and these into files
//
// The public names are those of surface_api.h. Those of the static functions are invented.
#include "surface_api.h"
#include "blt.h"
#include "d3dx_error.h"
#include "surface_lock.h"

// D3DXGetImageInfoFromFileInMemory: describes the image in memory without its pixels.
HRESULT __stdcall D3DXGetImageInfoFromFileInMemory(const void *data, UINT size,
                                                   D3DXIMAGE_INFO *info)
{
    CD3DXImage image;

    HRESULT hr = image.Load(data, size, info, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// D3DXLoadSurfaceFromMemory: fills a rectangle of a surface with pixels from memory.
HRESULT __stdcall D3DXLoadSurfaceFromMemory(IDirect3DSurface9 *dest,
                                            const PALETTEENTRY *destPalette, const RECT *destRect,
                                            const void *data, D3DFORMAT format, UINT pitch,
                                            const PALETTEENTRY *palette, const RECT *sourceRect,
                                            DWORD filter, D3DCOLOR colorKey)
{
    CD3DXBlt blt;
    CD3DXSurfaceLock lock;

    if (!dest) {
        return D3DERR_INVALIDCALL;
    }
    if (!data) {
        return D3DERR_INVALIDCALL;
    }
    if (!sourceRect) {
        return D3DERR_INVALIDCALL;
    }
    if (filter == D3DX_DEFAULT) {
        filter = D3DX_FILTER_TRIANGLE | D3DX_FILTER_DITHER;
    }

    D3DX_BLT to;
    HRESULT hr = lock.Lock(&to, dest, destPalette, destRect, 0, 0);
    if (FAILED(hr)) {
        return hr;
    }

    D3DX_BLT from;
    from.data = (BYTE *)data;
    from.format = format;
    from.rowPitch = pitch;
    from.slicePitch = 0;
    *(RECT *)&from.size = *sourceRect;
    from.size.Front = 0;
    from.size.Back = 1;
    from.box = from.size;
    from.gammaEncoded = to.gammaEncoded;
    from.colorKey = colorKey;
    from.palette = palette;

    hr = blt.Blt(&to, &from, filter);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// SaveSurface: writes a rectangle of a surface to a file.
static HRESULT SaveSurface(const void *name, D3DXIMAGE_FILEFORMAT fileFormat,
                           IDirect3DSurface9 *source, const PALETTEENTRY *palette, const RECT *rect,
                           BOOL wide)
{
    CD3DXImage image;
    CD3DXSurfaceLock lock;

    if (!name) {
        return D3DERR_INVALIDCALL;
    }
    if (!source) {
        return D3DERR_INVALIDCALL;
    }

    D3DX_BLT blt;
    HRESULT hr = lock.Lock(&blt, source, palette, rect, 0, D3DX_LOCK_READONLY);
    if (FAILED(hr)) {
        return hr;
    }
    hr = image.Attach(&blt);
    if (FAILED(hr)) {
        return hr;
    }
    hr = image.Save(name, fileFormat, wide);
    if (FAILED(hr)) {
        return hr;
    }

    D3DSURFACE_DESC desc;
    source->GetDesc(&desc);
    if (desc.Pool == D3DPOOL_DEFAULT) {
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

// D3DXSaveSurfaceToFileA: writes a rectangle of a surface to a file.
HRESULT __stdcall D3DXSaveSurfaceToFileA(LPCSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                         IDirect3DSurface9 *source, const PALETTEENTRY *palette,
                                         const RECT *rect)
{
    return SaveSurface(name, fileFormat, source, palette, rect, 0);
}

// D3DXSaveSurfaceToFileW: writes a rectangle of a surface to a file with a wide name.
HRESULT __stdcall D3DXSaveSurfaceToFileW(LPCWSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                         IDirect3DSurface9 *source, const PALETTEENTRY *palette,
                                         const RECT *rect)
{
    return SaveSurface(name, fileFormat, source, palette, rect, 1);
}

// D3DXLoadVolumeFromMemory: fills a box of a volume with pixels from memory.
HRESULT __stdcall D3DXLoadVolumeFromMemory(IDirect3DVolume9 *dest, const PALETTEENTRY *destPalette,
                                           const D3DBOX *destBox, const void *data,
                                           D3DFORMAT format, UINT rowPitch, UINT slicePitch,
                                           const PALETTEENTRY *palette, const D3DBOX *sourceBox,
                                           DWORD filter, D3DCOLOR colorKey)
{
    CD3DXBlt blt;
    CD3DXVolumeLock lock;

    if (!dest) {
        return D3DERR_INVALIDCALL;
    }
    if (!data) {
        return D3DERR_INVALIDCALL;
    }
    if (!sourceBox) {
        return D3DERR_INVALIDCALL;
    }
    if (filter == D3DX_DEFAULT) {
        filter = D3DX_FILTER_TRIANGLE | D3DX_FILTER_DITHER;
    }

    D3DX_BLT to;
    HRESULT hr = lock.Lock(&to, dest, destPalette, destBox, 0, 0);
    if (FAILED(hr)) {
        return hr;
    }

    D3DX_BLT from;
    from.data = (BYTE *)data;
    from.format = format;
    from.rowPitch = rowPitch;
    from.slicePitch = slicePitch;
    from.size = *sourceBox;
    from.box = *sourceBox;
    from.gammaEncoded = to.gammaEncoded;
    from.colorKey = colorKey;
    from.palette = palette;

    hr = blt.Blt(&to, &from, filter);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// SaveVolume: writes a box of a volume to a file.
static HRESULT SaveVolume(const void *name, D3DXIMAGE_FILEFORMAT fileFormat,
                          IDirect3DVolume9 *source, const PALETTEENTRY *palette, const D3DBOX *box,
                          BOOL wide)
{
    CD3DXImage image;
    CD3DXVolumeLock lock;

    if (!name) {
        return D3DERR_INVALIDCALL;
    }
    if (!source) {
        return D3DERR_INVALIDCALL;
    }

    D3DX_BLT blt;
    HRESULT hr = lock.Lock(&blt, source, palette, box, 0, D3DX_LOCK_READONLY);
    if (FAILED(hr)) {
        return hr;
    }
    hr = image.Attach(&blt);
    if (FAILED(hr)) {
        return hr;
    }
    hr = image.Save(name, fileFormat, wide);
    if (FAILED(hr)) {
        return hr;
    }

    D3DVOLUME_DESC desc;
    source->GetDesc(&desc);
    if (desc.Pool == D3DPOOL_DEFAULT) {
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

// D3DXSaveVolumeToFileA: writes a box of a volume to a file.
HRESULT __stdcall D3DXSaveVolumeToFileA(LPCSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                        IDirect3DVolume9 *source, const PALETTEENTRY *palette,
                                        const D3DBOX *box)
{
    return SaveVolume(name, fileFormat, source, palette, box, 0);
}

// D3DXSaveVolumeToFileW: writes a box of a volume to a file with a wide name.
HRESULT __stdcall D3DXSaveVolumeToFileW(LPCWSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                        IDirect3DVolume9 *source, const PALETTEENTRY *palette,
                                        const D3DBOX *box)
{
    return SaveVolume(name, fileFormat, source, palette, box, 1);
}
