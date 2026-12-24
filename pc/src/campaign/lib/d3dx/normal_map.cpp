// normal_map.cpp -- D3DX 9: makes a normal map from a height map
//
// D3DXComputeNormalMap is a name of the library's public interface: the arguments and the checks identify
// it. The other names are invented.
#include "block_codec.h"
#include "d3dx_error.h"
#include "math_inline.h"
#include "pixel_formats.h"
#include "surface_api.h"
#include "surface_lock.h"

#include <math.h>

#define D3DX_CHANNEL_RED 1
#define D3DX_CHANNEL_BLUE 2
#define D3DX_CHANNEL_GREEN 4
#define D3DX_CHANNEL_ALPHA 8
#define D3DX_CHANNEL_LUMINANCE 16

#define D3DX_NORMALMAP_MIRROR_U 0x10000
#define D3DX_NORMALMAP_MIRROR_V 0x20000
#define D3DX_NORMALMAP_INVERTSIGN 0x80000
#define D3DX_NORMALMAP_COMPUTE_OCCLUSION 0x100000

// RELEASE: gives up an interface pointer.
#define RELEASE(object)      \
    if (object) {            \
        (object)->Release(); \
        (object) = 0;        \
    }

// ColorHeight: takes the height from the wanted channel of a colour.
static FLOAT ColorHeight(const D3DXCOLOR *color, DWORD channel)
{
    switch (channel) {
    case D3DX_CHANNEL_RED:
        return color->r;
    case D3DX_CHANNEL_BLUE:
        return color->b;
    case D3DX_CHANNEL_GREEN:
        return color->g;
    case D3DX_CHANNEL_ALPHA:
        return color->a;
    case D3DX_CHANNEL_LUMINANCE:
        return color->r * 0.2125f + color->g * 0.7154f + color->b * 0.0721f;
    default:
        return 0.0f;
    }
}

extern "C" {

// D3DXComputeNormalMap: computes the normals of a height map for all levels of a texture.
HRESULT __stdcall D3DXComputeNormalMap(IDirect3DTexture9 *texture, IDirect3DTexture9 *source,
                                       const PALETTEENTRY *palette, DWORD flags, DWORD channel,
                                       FLOAT amplitude)
{
    HRESULT hr;
    CD3DXCodec *sourceCodec = 0;
    CD3DXCodec *destCodec = 0;
    IDirect3DSurface9 *sourceSurface = 0;
    IDirect3DSurface9 *destSurface = 0;
    CD3DXSurfaceLock destLock;
    CD3DXSurfaceLock sourceLock;

    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (!source) {
        return D3DERR_INVALIDCALL;
    }
    if (flags == D3DX_DEFAULT) {
        flags = 0;
    }
    if (flags & ~(D3DX_NORMALMAP_MIRROR_U | D3DX_NORMALMAP_MIRROR_V | D3DX_NORMALMAP_INVERTSIGN
                  | D3DX_NORMALMAP_COMPUTE_OCCLUSION)) {
        return D3DERR_INVALIDCALL;
    }
    if (channel == D3DX_DEFAULT) {
        channel = D3DX_CHANNEL_RED;
    }
    switch (channel) {
    case D3DX_CHANNEL_RED:
    case D3DX_CHANNEL_BLUE:
    case D3DX_CHANNEL_GREEN:
    case D3DX_CHANNEL_ALPHA:
    case D3DX_CHANNEL_LUMINANCE:
        break;
    default:
        return D3DERR_INVALIDCALL;
    }

    D3DSURFACE_DESC destDesc;
    D3DSURFACE_DESC sourceDesc;
    if (FAILED(texture->GetLevelDesc(0, &destDesc))) {
        return E_FAIL;
    }
    if (FAILED(source->GetLevelDesc(0, &sourceDesc))) {
        return E_FAIL;
    }

    const PixelFormatInfo *sourceFormat = FindPixelFormat(sourceDesc.Format);
    const PixelFormatInfo *destFormat = FindPixelFormat(destDesc.Format);
    if (!sourceFormat->format || !destFormat->format) {
        return D3DERR_INVALIDCALL;
    }
    if (sourceFormat->kind != 0 && sourceFormat->kind != 1 && sourceFormat->kind != 2
        && sourceFormat->kind != 4) {
        return D3DERR_INVALIDCALL;
    }
    if (destFormat->kind != 0) {
        return D3DERR_INVALIDCALL;
    }
    if (destFormat->channelBits[2] < 2 || destFormat->channelBits[3] < 2
        || destFormat->channelBits[4] < 2) {
        return D3DERR_INVALIDCALL;
    }
    if (sourceDesc.Width != destDesc.Width || sourceDesc.Height != destDesc.Height) {
        return D3DERR_INVALIDCALL;
    }
    UINT sourceLevels = source->GetLevelCount();
    UINT levels = texture->GetLevelCount();
    if (sourceLevels != levels) {
        return D3DERR_INVALIDCALL;
    }

    D3DSURFACE_DESC topDesc;
    hr = texture->GetLevelDesc(0, &topDesc);
    if (FAILED(hr)) {
        return hr;
    }

    // Three rows of heights with one more texel at each end.
    D3DXCOLOR *lastColors = new D3DXCOLOR[topDesc.Width];
    D3DXCOLOR *firstColors = new D3DXCOLOR[topDesc.Width];
    D3DXCOLOR *nextColors = new D3DXCOLOR[topDesc.Width];
    D3DXCOLOR *normals = new D3DXCOLOR[topDesc.Width];
    FLOAT *above = new FLOAT[topDesc.Width + 2];
    FLOAT *current = new FLOAT[topDesc.Width + 2];
    FLOAT *below = new FLOAT[topDesc.Width + 2];
    if (!firstColors || !nextColors || !normals || !lastColors || !above || !current || !below) {
        hr = E_OUTOFMEMORY;
        goto failed;
    }

    for (UINT level = 0; level < levels; level++) {
        D3DX_BLT destBlt;
        D3DX_BLT sourceBlt;
        texture->GetSurfaceLevel(level, &destSurface);
        source->GetSurfaceLevel(level, &sourceSurface);
        if (level == 0) {
            hr = destLock.Lock(&destBlt, destSurface, 0, 0, 0, D3DX_LOCK_DISCARD);
        } else {
            hr = destLock.Lock(&destBlt, destSurface, 0, 0, 0, 0);
        }
        if (FAILED(hr)) {
            goto done;
        }
        if (texture == source) {
            hr = sourceLock.Lock(&sourceBlt, sourceSurface, palette, 0, 0,
                                 D3DX_LOCK_READONLY | D3DX_LOCK_COPY);
        } else {
            hr = sourceLock.Lock(&sourceBlt, sourceSurface, palette, 0, 0, D3DX_LOCK_READONLY);
        }
        if (FAILED(hr)) {
            goto done;
        }
        hr = texture->GetLevelDesc(level, &destDesc);
        if (FAILED(hr)) {
            goto done;
        }
        hr = source->GetLevelDesc(level, &sourceDesc);
        if (FAILED(hr)) {
            goto done;
        }
        sourceCodec = CreateCodec(&sourceBlt);
        destCodec = CreateCodec(&destBlt);
        if (!sourceCodec || !destCodec) {
            hr = E_FAIL;
            goto failed;
        }

        sourceCodec->Decode(sourceDesc.Height - 1, 0, lastColors);
        sourceCodec->Decode(0, 0, firstColors);
        above[0] = ColorHeight(&lastColors[sourceDesc.Width - 1], channel);
        current[0] = ColorHeight(&firstColors[sourceDesc.Width - 1], channel);
        above[sourceDesc.Width + 1] = ColorHeight(&lastColors[0], channel);
        current[sourceDesc.Width + 1] = ColorHeight(&firstColors[0], channel);
        int x;
        for (x = 0; x < (int)sourceDesc.Width; x++) {
            above[x + 1] = ColorHeight(&lastColors[x], channel);
            current[x + 1] = ColorHeight(&firstColors[x], channel);
        }

        for (int y = 0; y < (int)sourceDesc.Height; y++) {
            sourceCodec->Decode((y + 1) % sourceDesc.Height, 0, nextColors);
            below[0] = ColorHeight(&nextColors[sourceDesc.Width - 1], channel);
            below[sourceDesc.Width + 1] = ColorHeight(&nextColors[0], channel);
            for (x = 0; x < (int)sourceDesc.Width; x++) {
                below[x + 1] = ColorHeight(&nextColors[x], channel);
            }

            for (x = 0; x < (int)sourceDesc.Width; x++) {
                int samples = 0;
                FLOAT slopeU = 0.0f;
                if (x != 0 || !(flags & D3DX_NORMALMAP_MIRROR_U)) {
                    slopeU = current[x] + current[x + 1];
                    samples++;
                }
                if (x < (int)sourceDesc.Width - 1 || !(flags & D3DX_NORMALMAP_MIRROR_U)) {
                    slopeU -= current[x + 1] + current[x + 2];
                    samples++;
                }
                slopeU = samples == 1 ? slopeU * amplitude : slopeU * amplitude * 0.5f;

                samples = 0;
                FLOAT slopeV = 0.0f;
                if (y != 0 || !(flags & D3DX_NORMALMAP_MIRROR_V)) {
                    slopeV = above[x + 1] + current[x + 1];
                    samples++;
                }
                if (y < (int)sourceDesc.Height - 1 || !(flags & D3DX_NORMALMAP_MIRROR_V)) {
                    slopeV -= current[x + 1] + below[x + 1];
                    samples++;
                }
                slopeV = samples == 1 ? slopeV * amplitude : slopeV * amplitude * 0.5f;

                D3DXVECTOR3 tangentU(-1.0f, 0.0f, slopeU);
                D3DXVECTOR3 tangentV(0.0f, -1.0f, slopeV);
                D3DXVECTOR3 normal;
                D3DXVec3Cross(&normal, &tangentU, &tangentV);
                D3DXVec3Normalize(&normal, &normal);

                FLOAT visible = 1.0f;
                if (flags & D3DX_NORMALMAP_COMPUTE_OCCLUSION) {
                    FLOAT heights[8];
                    heights[0] = above[x];
                    heights[1] = above[x + 1];
                    heights[2] = above[x + 2];
                    heights[3] = current[x];
                    heights[4] = current[x + 2];
                    heights[5] = below[x];
                    heights[6] = below[x + 1];
                    heights[7] = below[x + 2];
                    FLOAT sum = 0.0f;
                    FLOAT height = current[x + 1];
                    for (int i = 0; i < 8; i++) {
                        heights[i] -= height;
                        if (heights[i] < 0.0f) {
                            heights[i] = 0.0f;
                        }
                        sum += heights[i];
                    }
                    FLOAT slope = sum * amplitude * 0.125f;
                    if (slope > 0.0f) {
                        FLOAT length = sqrtf(slope * slope + 1.0f);
                        visible = (length - slope) / length;
                    }
                }

                if (flags & D3DX_NORMALMAP_INVERTSIGN) {
                    normals[x].r = 0.5f - normal.x * 0.5f;
                    normals[x].g = 0.5f - normal.y * 0.5f;
                    normals[x].b = 0.5f - normal.z * 0.5f;
                    normals[x].a = visible;
                } else {
                    normals[x].r = (normal.x + 1.0f) * 0.5f;
                    normals[x].g = (normal.y + 1.0f) * 0.5f;
                    normals[x].b = (normal.z + 1.0f) * 0.5f;
                    normals[x].a = visible;
                }
            }
            destCodec->Encode(y, 0, normals);

            FLOAT *free = above;
            above = current;
            current = below;
            below = free;
        }
        delete sourceCodec;
        delete destCodec;
        RELEASE(sourceSurface);
        RELEASE(destSurface);
    }
    hr = S_OK;

    if (sourceDesc.Pool == D3DPOOL_DEFAULT && destDesc.Pool != D3DPOOL_DEFAULT) {
        IDirect3DDevice9 *device;
        source->GetDevice(&device);
        HRESULT lost = device->TestCooperativeLevel();
        device->Release();
        if (lost != S_OK) {
            hr = D3DERR_DEVICELOST;
            goto done;
        }
    }
    hr = S_OK;
    goto done;

failed:
    delete sourceCodec;
    delete destCodec;

done:
    RELEASE(sourceSurface);
    RELEASE(destSurface);
    delete[] lastColors;
    delete[] firstColors;
    delete[] nextColors;
    delete[] normals;
    delete[] above;
    delete[] current;
    delete[] below;
    return hr;
}

} // extern "C"
