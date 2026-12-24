// texture_saving.cpp -- D3DX 9: writes a texture with all its faces and levels to a file
//
// The names of the functions are invented.
#include "surface_api.h"
#include "d3dx_error.h"
#include "surface_lock.h"

#include <string.h>

// RELEASE: gives up an interface pointer.
#define RELEASE(object)      \
    if (object) {            \
        (object)->Release(); \
        (object) = 0;        \
    }

// SaveTexture: writes a texture to a file. Only the DDS format takes more than one face and level.
HRESULT __stdcall SaveTexture(const void *name, D3DXIMAGE_FILEFORMAT fileFormat,
                              IDirect3DBaseTexture9 *texture, const PALETTEENTRY *palette,
                              BOOL wide)
{
    CD3DXImage image;
    HRESULT hr;
    UINT i;

    if (!name) {
        return D3DERR_INVALIDCALL;
    }
    if (!texture) {
        return D3DERR_INVALIDCALL;
    }

    D3DRESOURCETYPE type = texture->GetType();
    D3DPOOL pool;
    D3DSURFACE_DESC desc;
    D3DVOLUME_DESC volumeDesc;
    IDirect3DTexture9 *flat;
    IDirect3DVolumeTexture9 *solid;
    IDirect3DCubeTexture9 *cube;
    switch (type) {
    case D3DRTYPE_TEXTURE:
        flat = (IDirect3DTexture9 *)texture;
        flat->GetLevelDesc(0, &desc);
        pool = desc.Pool;
        break;
    case D3DRTYPE_VOLUMETEXTURE:
        solid = (IDirect3DVolumeTexture9 *)texture;
        solid->GetLevelDesc(0, &volumeDesc);
        pool = volumeDesc.Pool;
        break;
    case D3DRTYPE_CUBETEXTURE:
        cube = (IDirect3DCubeTexture9 *)texture;
        cube->GetLevelDesc(0, &desc);
        pool = desc.Pool;
        break;
    default:
        return D3DERR_INVALIDCALL;
    }

    UINT faces;
    UINT levels;
    if (fileFormat == D3DXIFF_DDS) {
        faces = type == D3DRTYPE_CUBETEXTURE ? 6 : 1;
        levels = texture->GetLevelCount();
    } else {
        faces = 1;
        levels = 1;
    }

    UINT count = levels * faces;
    IDirect3DSurface9 **surfaces = 0;
    IDirect3DVolume9 **volumes = 0;
    CD3DXSurfaceLock *surfaceLocks = 0;
    CD3DXVolumeLock *volumeLocks = 0;
    switch (type) {
    case D3DRTYPE_TEXTURE:
    case D3DRTYPE_CUBETEXTURE:
        surfaceLocks = new CD3DXSurfaceLock[count];
        if (!surfaceLocks) {
            goto outOfMemory;
        }
        surfaces = new IDirect3DSurface9 *[count];
        if (!surfaces) {
            goto outOfMemory;
        }
        memset(surfaces, 0, count * sizeof(IDirect3DSurface9 *));
        break;
    case D3DRTYPE_VOLUMETEXTURE:
        volumeLocks = new CD3DXVolumeLock[count];
        if (!volumeLocks) {
            goto outOfMemory;
        }
        volumes = new IDirect3DVolume9 *[count];
        if (!volumes) {
            goto outOfMemory;
        }
        memset(volumes, 0, count * sizeof(IDirect3DVolume9 *));
        break;
    }

    CD3DXImage *faceImage = &image;
    for (UINT face = 0; face < faces; face++) {
        if (face) {
            CD3DXImage *next = new CD3DXImage;
            if (!next) {
                goto outOfMemory;
            }
            faceImage->m_nextFace = next;
            faceImage = next;
        }

        CD3DXImage *levelImage = faceImage;
        for (UINT level = 0; level < levels; level++) {
            if (level) {
                CD3DXImage *next = new CD3DXImage;
                if (!next) {
                    goto outOfMemory;
                }
                levelImage->m_nextLevel = next;
                levelImage = next;
            }

            UINT index = face * levels + level;
            switch (type) {
            case D3DRTYPE_TEXTURE:
                hr = flat->GetSurfaceLevel(level, &surfaces[index]);
                break;
            case D3DRTYPE_VOLUMETEXTURE:
                hr = solid->GetVolumeLevel(level, &volumes[index]);
                break;
            case D3DRTYPE_CUBETEXTURE:
                hr = cube->GetCubeMapSurface((D3DCUBEMAP_FACES)face, level, &surfaces[index]);
                break;
            }
            if (FAILED(hr)) {
                goto done;
            }

            D3DX_BLT blt;
            switch (type) {
            case D3DRTYPE_TEXTURE:
            case D3DRTYPE_CUBETEXTURE:
                hr = surfaceLocks[index].Lock(&blt, surfaces[index], palette, 0, 0,
                                              D3DX_LOCK_READONLY);
                break;
            case D3DRTYPE_VOLUMETEXTURE:
                hr = volumeLocks[index].Lock(&blt, volumes[index], palette, 0, 0,
                                             D3DX_LOCK_READONLY);
                break;
            }
            if (FAILED(hr)) {
                goto done;
            }
            hr = levelImage->Attach(&blt);
            if (FAILED(hr)) {
                goto done;
            }
        }
    }

    hr = image.Save(name, fileFormat, wide);
    if (FAILED(hr)) {
        goto done;
    }
    if (pool == D3DPOOL_DEFAULT) {
        IDirect3DDevice9 *device;
        texture->GetDevice(&device);
        device->TestCooperativeLevel();
        device->Release();
    }
    hr = S_OK;
    goto done;

outOfMemory:
    hr = E_OUTOFMEMORY;

done:
    delete[] surfaceLocks;
    delete[] volumeLocks;
    if (surfaces) {
        for (i = 0; i < count; i++) {
            RELEASE(surfaces[i]);
        }
        delete[] surfaces;
    }
    if (volumes) {
        for (i = 0; i < count; i++) {
            RELEASE(volumes[i]);
        }
        delete[] volumes;
    }
    return hr;
}
