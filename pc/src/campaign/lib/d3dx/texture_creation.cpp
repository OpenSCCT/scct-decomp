// texture_creation.cpp -- D3DX 9: textures without an image and what a device demands of them
//
// The public names are those of surface_api.h. Those of the static functions are invented.
#include "surface_api.h"
#include "d3dx_error.h"
#include "debug_mute.h"
#include "pixel_formats.h"

#define D3DX_FILTER_MIRROR 0x70000

// The bits of a usage that only ask what a format can do.
#define D3DUSAGE_QUERY_MASK 0x1f8000
// The other bits of a usage that a texture may have.
#define D3DUSAGE_VALID_MASK 0x4613
#define D3DUSAGE_AUTOGENMIPMAP 0x400

#define D3DPTEXTURECAPS_POW2 0x2
#define D3DPTEXTURECAPS_SQUAREONLY 0x20
#define D3DPTEXTURECAPS_NONPOW2CONDITIONAL 0x100
#define D3DPTEXTURECAPS_MIPMAP 0x4000
#define D3DPTEXTURECAPS_MIPVOLUMEMAP 0x8000
#define D3DPTEXTURECAPS_CUBEMAP_POW2 0x20000
#define D3DPTEXTURECAPS_VOLUMEMAP_POW2 0x40000

#define max(a, b) (((a) > (b)) ? (a) : (b))

// RELEASE: gives up an interface pointer.
#define RELEASE(object)      \
    if (object) {            \
        (object)->Release(); \
        (object) = 0;        \
    }

// IS_POWER_OF_TWO: true for zero as well.
#define IS_POWER_OF_TWO(size) (((size) & ((size) - 1)) == 0)

// RoundUpToPowerOfTwo: raises a size to the next power of two.
static __forceinline void RoundUpToPowerOfTwo(UINT &size)
{
    UINT wanted = size;
    for (size = 1; size < wanted; size <<= 1) {
    }
}

// LevelCount: how often a size can be halved until nothing is left.
static __forceinline UINT LevelCount(UINT size)
{
    UINT count = 0;
    while (size) {
        size >>= 1;
        count++;
    }
    return count;
}

// CheckRequirements: changes the size, levels and format of a texture to what the device can use. A null
// pointer or D3DX_DEFAULT leaves the choice to the function.
static HRESULT CheckRequirements(IDirect3DDevice9 *device, UINT *width, UINT *height, UINT *depth,
                                 UINT *mipLevels, DWORD usage, D3DFORMAT *format, D3DPOOL pool,
                                 D3DRESOURCETYPE type)
{
    if (!device) {
        return D3DERR_INVALIDCALL;
    }
    if (usage == D3DX_DEFAULT) {
        usage = 0;
    }
    if (usage & ~(D3DUSAGE_QUERY_MASK | D3DUSAGE_VALID_MASK)) {
        return D3DERR_INVALIDCALL;
    }
    if (pool != D3DPOOL_DEFAULT && pool != D3DPOOL_MANAGED && pool != D3DPOOL_SYSTEMMEM
        && pool != D3DPOOL_SCRATCH) {
        return D3DERR_INVALIDCALL;
    }

    int chosen = format ? *format : D3DFMT_UNKNOWN;
    if (pool != D3DPOOL_SCRATCH) {
        chosen = ClosestDeviceFormat(device, usage, type, FindPixelFormat(chosen));
        if (!chosen) {
            return D3DERR_NOTAVAILABLE;
        }
    } else if (!chosen) {
        chosen = D3DFMT_A8R8G8B8;
    }

    UINT w = width ? *width : D3DX_DEFAULT;
    UINT h = height ? *height : D3DX_DEFAULT;
    UINT d = depth ? *depth : D3DX_DEFAULT;
    UINT levels = mipLevels ? *mipLevels : D3DX_DEFAULT;

    if (w == D3DX_DEFAULT) {
        if (h == D3DX_DEFAULT) {
            w = h = 256;
        } else {
            w = h;
        }
    } else if (h == D3DX_DEFAULT) {
        h = w;
    }
    if (w == 0) {
        w = 1;
    }
    if (h == 0) {
        h = 1;
    }
    if (type == D3DRTYPE_CUBETEXTURE) {
        w = h = max(w, h);
    }
    if (d == D3DX_DEFAULT || d == 0) {
        d = 1;
    }

    D3DCAPS9 caps;
    if (pool != D3DPOOL_SCRATCH) {
        device->GetDeviceCaps(&caps);

        if (type == D3DRTYPE_VOLUMETEXTURE) {
            if (d > caps.MaxVolumeExtent) {
                d = caps.MaxVolumeExtent;
            }
            if (w > caps.MaxVolumeExtent) {
                w = caps.MaxVolumeExtent;
            }
            if (h > caps.MaxVolumeExtent) {
                h = caps.MaxVolumeExtent;
            }
        } else {
            if (w > caps.MaxTextureWidth) {
                w = caps.MaxTextureWidth;
            }
            if (h > caps.MaxTextureHeight) {
                h = caps.MaxTextureHeight;
            }
            if (type == D3DRTYPE_TEXTURE) {
                UINT ratio = caps.TextureCaps & D3DPTEXTURECAPS_SQUAREONLY ? 1 : caps.MaxTextureAspectRatio;
                if (ratio) {
                    if (w > ratio * h) {
                        w = ratio * h;
                    }
                    if (h > ratio * w) {
                        h = ratio * w;
                    }
                }
            }
        }

        DWORD powerOfTwo;
        switch (type) {
        case D3DRTYPE_TEXTURE:
            powerOfTwo = D3DPTEXTURECAPS_POW2;
            break;
        case D3DRTYPE_VOLUMETEXTURE:
            powerOfTwo = D3DPTEXTURECAPS_VOLUMEMAP_POW2;
            break;
        case D3DRTYPE_CUBETEXTURE:
            powerOfTwo = D3DPTEXTURECAPS_CUBEMAP_POW2;
            break;
        }
        if (levels == 1 && (caps.TextureCaps & D3DPTEXTURECAPS_NONPOW2CONDITIONAL)) {
            powerOfTwo = 0;
        }
        if (caps.TextureCaps & powerOfTwo) {
            RoundUpToPowerOfTwo(w);
            RoundUpToPowerOfTwo(h);
            RoundUpToPowerOfTwo(d);
        }
    }

    switch (chosen) {
    case D3DFMT_DXT1:
    case D3DFMT_DXT2:
    case D3DFMT_DXT3:
    case D3DFMT_DXT4:
    case D3DFMT_DXT5:
        w = (w + 3) & ~3;
        h = (h + 3) & ~3;
        break;
    }

    DWORD mipmaps;
    switch (type) {
    case D3DRTYPE_TEXTURE:
        mipmaps = D3DPTEXTURECAPS_MIPMAP;
        break;
    case D3DRTYPE_VOLUMETEXTURE:
        mipmaps = D3DPTEXTURECAPS_MIPVOLUMEMAP;
        break;
    case D3DRTYPE_CUBETEXTURE:
        mipmaps = D3DPTEXTURECAPS_MIPCUBEMAP;
        break;
    }

    if (pool != D3DPOOL_SCRATCH
        && (!(caps.TextureCaps & mipmaps)
            || ((caps.TextureCaps & D3DPTEXTURECAPS_NONPOW2CONDITIONAL)
                && ((w & (w - 1)) || (h & (h - 1)) || (d & (d - 1)))))) {
        levels = 1;
    } else {
        UINT widthLevels = LevelCount(w);
        UINT heightLevels = LevelCount(h);
        UINT depthLevels = LevelCount(d);
        UINT most = max(widthLevels, heightLevels);
        if (type == D3DRTYPE_VOLUMETEXTURE) {
            most = max(depthLevels, most);
        }
        if (levels > most || levels == 0) {
            levels = most;
        }
        if (levels != 1 && (usage & D3DUSAGE_AUTOGENMIPMAP)) {
            levels = 0;
        }
    }

    if (width) {
        *width = w;
    }
    if (height) {
        *height = h;
    }
    if (depth) {
        *depth = d;
    }
    if (mipLevels) {
        *mipLevels = levels;
    }
    if (format) {
        *format = (D3DFORMAT)chosen;
    }
    return S_OK;
}

// D3DXCheckTextureRequirements: changes the parameters of a texture to what the device can use.
HRESULT __stdcall D3DXCheckTextureRequirements(IDirect3DDevice9 *device, UINT *width, UINT *height,
                                               UINT *mipLevels, DWORD usage, D3DFORMAT *format,
                                               D3DPOOL pool)
{
    return CheckRequirements(device, width, height, 0, mipLevels, usage, format, pool,
                             D3DRTYPE_TEXTURE);
}

// D3DXCheckCubeTextureRequirements: changes the parameters of a cube texture to what the device can use.
HRESULT __stdcall D3DXCheckCubeTextureRequirements(IDirect3DDevice9 *device, UINT *size,
                                                   UINT *mipLevels, DWORD usage, D3DFORMAT *format,
                                                   D3DPOOL pool)
{
    return CheckRequirements(device, size, size, 0, mipLevels, usage, format, pool,
                             D3DRTYPE_CUBETEXTURE);
}

// D3DXCheckVolumeTextureRequirements: changes the parameters of a volume texture to what the device can use.
HRESULT __stdcall D3DXCheckVolumeTextureRequirements(IDirect3DDevice9 *device, UINT *width,
                                                     UINT *height, UINT *depth, UINT *mipLevels,
                                                     DWORD usage, D3DFORMAT *format, D3DPOOL pool)
{
    return CheckRequirements(device, width, height, depth, mipLevels, usage, format, pool,
                             D3DRTYPE_VOLUMETEXTURE);
}

// D3DXCreateTexture: makes a texture with the nearest size and format the device can use.
HRESULT __stdcall D3DXCreateTexture(IDirect3DDevice9 *device, UINT width, UINT height,
                                    UINT mipLevels, DWORD usage, D3DFORMAT format, D3DPOOL pool,
                                    IDirect3DTexture9 **texture)
{
    if (!device) {
        return D3DERR_INVALIDCALL;
    }
    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (usage == D3DX_DEFAULT) {
        usage = 0;
    }

    HRESULT hr = D3DXCheckTextureRequirements(device, &width, &height, &mipLevels, usage, &format,
                                              pool);
    if (FAILED(hr)) {
        return hr;
    }
    hr = device->CreateTexture(width, height, mipLevels, usage & ~D3DUSAGE_QUERY_MASK, format, pool,
                               texture, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// D3DXCreateCubeTexture: makes a cube texture with the nearest size and format the device can use.
HRESULT __stdcall D3DXCreateCubeTexture(IDirect3DDevice9 *device, UINT size, UINT mipLevels,
                                        DWORD usage, D3DFORMAT format, D3DPOOL pool,
                                        IDirect3DCubeTexture9 **texture)
{
    if (!device) {
        return D3DERR_INVALIDCALL;
    }
    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (usage == D3DX_DEFAULT) {
        usage = 0;
    }

    HRESULT hr = D3DXCheckCubeTextureRequirements(device, &size, &mipLevels, usage, &format, pool);
    if (FAILED(hr)) {
        return hr;
    }
    hr = device->CreateCubeTexture(size, mipLevels, usage & ~D3DUSAGE_QUERY_MASK, format, pool,
                                   texture, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// D3DXCreateVolumeTexture: makes a volume texture with the nearest size and format the device can use.
HRESULT __stdcall D3DXCreateVolumeTexture(IDirect3DDevice9 *device, UINT width, UINT height,
                                          UINT depth, UINT mipLevels, DWORD usage, D3DFORMAT format,
                                          D3DPOOL pool, IDirect3DVolumeTexture9 **texture)
{
    if (!device) {
        return D3DERR_INVALIDCALL;
    }
    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (usage == D3DX_DEFAULT) {
        usage = 0;
    }

    HRESULT hr = D3DXCheckVolumeTextureRequirements(device, &width, &height, &depth, &mipLevels,
                                                    usage, &format, pool);
    if (FAILED(hr)) {
        return hr;
    }
    hr = device->CreateVolumeTexture(width, height, depth, mipLevels, usage & ~D3DUSAGE_QUERY_MASK,
                                     format, pool, texture, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// D3DXFilterTexture: makes the smaller levels of a texture from one of its levels.
HRESULT __stdcall D3DXFilterTexture(IDirect3DBaseTexture9 *texture, const PALETTEENTRY *palette,
                                    UINT level, DWORD filter)
{
    if (!texture) {
        return D3DERR_INVALIDCALL;
    }

    D3DRESOURCETYPE type = texture->GetType();
    IDirect3DTexture9 *flat;
    IDirect3DVolumeTexture9 *solid;
    IDirect3DCubeTexture9 *cube;
    switch (type) {
    case D3DRTYPE_TEXTURE:
        flat = (IDirect3DTexture9 *)texture;
        break;
    case D3DRTYPE_VOLUMETEXTURE:
        solid = (IDirect3DVolumeTexture9 *)texture;
        break;
    case D3DRTYPE_CUBETEXTURE:
        cube = (IDirect3DCubeTexture9 *)texture;
        break;
    default:
        return D3DERR_INVALIDCALL;
    }

    if (filter == D3DX_DEFAULT) {
        D3DSURFACE_DESC desc;
        D3DVOLUME_DESC volumeDesc;
        BOOL powersOfTwo;
        switch (type) {
        case D3DRTYPE_TEXTURE:
            flat->GetLevelDesc(0, &desc);
            powersOfTwo = IS_POWER_OF_TWO(desc.Width) && IS_POWER_OF_TWO(desc.Height);
            break;
        case D3DRTYPE_VOLUMETEXTURE:
            solid->GetLevelDesc(0, &volumeDesc);
            powersOfTwo = IS_POWER_OF_TWO(volumeDesc.Width) && IS_POWER_OF_TWO(volumeDesc.Height)
                && IS_POWER_OF_TWO(volumeDesc.Depth);
            break;
        case D3DRTYPE_CUBETEXTURE:
            cube->GetLevelDesc(0, &desc);
            powersOfTwo = IS_POWER_OF_TWO(desc.Width) && IS_POWER_OF_TWO(desc.Height);
            break;
        }
        if (powersOfTwo) {
            filter = D3DX_FILTER_BOX;
        } else {
            filter = D3DX_FILTER_TRIANGLE | D3DX_FILTER_DITHER;
        }
    }
    if (type == D3DRTYPE_CUBETEXTURE) {
        filter |= D3DX_FILTER_MIRROR;
    }
    if (filter & D3DX_FILTER_SRGB_OUT) {
        filter |= D3DX_FILTER_SRGB_IN | D3DX_FILTER_SRGB_OUT;
    } else {
        filter &= ~(D3DX_FILTER_SRGB_IN | D3DX_FILTER_SRGB_OUT);
    }

    UINT levels = texture->GetLevelCount();
    if (level == D3DX_DEFAULT) {
        level = 0;
    }
    if (level >= levels) {
        return D3DERR_INVALIDCALL;
    }

    HRESULT hr;
    IDirect3DSurface9 *surface = 0;
    IDirect3DVolume9 *volume = 0;
    IDirect3DSurface9 *mipSurface = 0;
    IDirect3DVolume9 *mipVolume = 0;
    UINT faces = type == D3DRTYPE_CUBETEXTURE ? 6 : 1;
    BOOL chained = (filter & 0xff) == D3DX_FILTER_POINT || (filter & 0xff) == D3DX_FILTER_BOX;

    for (UINT face = 0; face < faces; face++) {
        switch (type) {
        case D3DRTYPE_TEXTURE:
            hr = flat->GetSurfaceLevel(level, &surface);
            break;
        case D3DRTYPE_VOLUMETEXTURE:
            hr = solid->GetVolumeLevel(level, &volume);
            break;
        case D3DRTYPE_CUBETEXTURE:
            hr = cube->GetCubeMapSurface((D3DCUBEMAP_FACES)face, level, &surface);
            break;
        }
        if (FAILED(hr)) {
            goto done;
        }

        for (UINT mip = level + 1; mip < levels; mip++) {
            switch (type) {
            case D3DRTYPE_TEXTURE:
                hr = flat->GetSurfaceLevel(mip, &mipSurface);
                break;
            case D3DRTYPE_VOLUMETEXTURE:
                hr = solid->GetVolumeLevel(mip, &mipVolume);
                break;
            case D3DRTYPE_CUBETEXTURE:
                hr = cube->GetCubeMapSurface((D3DCUBEMAP_FACES)face, mip, &mipSurface);
                break;
            }
            if (FAILED(hr)) {
                goto done;
            }

            switch (type) {
            case D3DRTYPE_TEXTURE:
            case D3DRTYPE_CUBETEXTURE:
                hr = D3DXLoadSurfaceFromSurface(mipSurface, palette, 0, surface, palette, 0, filter,
                                                0);
                break;
            case D3DRTYPE_VOLUMETEXTURE:
                hr = D3DXLoadVolumeFromVolume(mipVolume, palette, 0, volume, palette, 0, filter, 0);
                break;
            }
            if (FAILED(hr)) {
                goto done;
            }

            if (chained) {
                RELEASE(surface);
                RELEASE(volume);
                surface = mipSurface;
                mipSurface = 0;
                volume = mipVolume;
                mipVolume = 0;
            } else {
                RELEASE(mipSurface);
                RELEASE(mipVolume);
            }
        }
        RELEASE(surface);
        RELEASE(volume);
    }
    hr = S_OK;

done:
    RELEASE(surface);
    RELEASE(volume);
    RELEASE(mipSurface);
    RELEASE(mipVolume);
    return hr;
}
