// texture_fill.cpp -- D3DX 9: textures whose texels a function or a texture shader computes
//
// The public names are those of the library's interface: the arguments and the calls identify the
// functions. The other names are invented.
#include "block_codec.h"
#include "d3dx_error.h"
#include "preshader.h"
#include "surface_api.h"
#include "surface_lock.h"

#include <float.h>

// RELEASE: gives up an interface pointer.
#define RELEASE(object)      \
    if (object) {            \
        (object)->Release(); \
        (object) = 0;        \
    }

typedef void (__stdcall *D3DXFILL2D)(D3DXVECTOR4 *color, const D3DXVECTOR2 *place,
                                     const D3DXVECTOR2 *texelSize, void *data);
typedef void (__stdcall *D3DXFILL3D)(D3DXVECTOR4 *color, const D3DXVECTOR3 *place,
                                     const D3DXVECTOR3 *texelSize, void *data);

// TextureShader: a texture shader with its constants, the data of the functions that run it.
struct TextureShader {
    const DWORD *code;
    double *constants;
    const DWORD *literals;
    UINT constantMask;
};

extern "C" {

// D3DXFillTexture: computes the texels of all levels of a texture.
HRESULT __stdcall D3DXFillTexture(IDirect3DTexture9 *texture, D3DXFILL2D function, void *data)
{
    HRESULT hr;
    IDirect3DSurface9 *surface = 0;
    CD3DXSurfaceLock lock;

    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }

    UINT levels = texture->GetLevelCount();
    D3DSURFACE_DESC topDesc;
    hr = texture->GetLevelDesc(0, &topDesc);
    if (FAILED(hr)) {
        return hr;
    }
    D3DXCOLOR *colors = new D3DXCOLOR[topDesc.Width];
    if (!colors) {
        hr = E_OUTOFMEMORY;
        goto done;
    }

    for (UINT level = 0; level < levels; level++) {
        D3DSURFACE_DESC desc;
        hr = texture->GetLevelDesc(level, &desc);
        if (FAILED(hr)) {
            goto done;
        }
        texture->GetSurfaceLevel(level, &surface);
        D3DX_BLT blt;
        if (level == 0) {
            hr = lock.Lock(&blt, surface, 0, 0, 0, D3DX_LOCK_DISCARD);
        } else {
            hr = lock.Lock(&blt, surface, 0, 0, 0, 0);
        }
        if (FAILED(hr)) {
            goto done;
        }

        int width = desc.Width;
        int height = desc.Height;
        FLOAT texelWidth = 1.0f / desc.Width;
        FLOAT texelHeight = 1.0f / desc.Height;
        D3DXVECTOR2 texelSize(texelWidth, texelHeight);
        CD3DXCodec *codec = CreateCodec(&blt);
        if (!codec) {
            hr = D3DERR_INVALIDCALL;
            goto done;
        }
        codec->MatchFloatChannels();

        for (int y = 0; y < height; y++) {
            D3DXCOLOR *color = colors;
            for (int x = 0; x < width; x++) {
                D3DXVECTOR2 place((x + 0.5f) * texelWidth, (y + 0.5f) * texelHeight);
                function((D3DXVECTOR4 *)color, &place, &texelSize, data);
                color++;
            }
            codec->Encode(y, 0, colors);
        }
        delete codec;
        RELEASE(surface);
    }
    hr = S_OK;

done:
    RELEASE(surface);
    delete[] colors;
    return hr;
}

// D3DXFillCubeTexture: computes the texels of all faces and levels of a cube texture. The place of a
// texel is on a cube from -1 to 1.
HRESULT __stdcall D3DXFillCubeTexture(IDirect3DCubeTexture9 *texture, D3DXFILL3D function,
                                      void *data)
{
    HRESULT hr;
    IDirect3DSurface9 *surface = 0;
    CD3DXSurfaceLock lock;

    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }

    UINT levels = texture->GetLevelCount();
    D3DSURFACE_DESC topDesc;
    hr = texture->GetLevelDesc(0, &topDesc);
    if (FAILED(hr)) {
        return hr;
    }
    D3DXCOLOR *colors = new D3DXCOLOR[topDesc.Width];
    if (!colors) {
        hr = E_OUTOFMEMORY;
        goto done;
    }

    for (UINT level = 0; level < levels; level++) {
        D3DX_BLT blt;
        D3DSURFACE_DESC desc;
        CD3DXCodec *codec;
        D3DXCOLOR *color;
        D3DXVECTOR3 place;
        D3DXVECTOR3 size;
        int x;
        int y;

        hr = texture->GetCubeMapSurface(D3DCUBEMAP_FACE_POSITIVE_X, level, &surface);
        if (FAILED(hr)) {
            goto done;
        }
        hr = texture->GetLevelDesc(level, &desc);
        if (FAILED(hr)) {
            goto done;
        }
        if (level == 0) {
            hr = lock.Lock(&blt, surface, 0, 0, 0, D3DX_LOCK_DISCARD);
        } else {
            hr = lock.Lock(&blt, surface, 0, 0, 0, 0);
        }
        if (FAILED(hr)) {
            goto done;
        }
        codec = CreateCodec(&blt);
        if (!codec) {
            hr = D3DERR_INVALIDCALL;
            goto done;
        }
        codec->MatchFloatChannels();
        int edge = desc.Width;
        FLOAT texelSize = 1.0f / desc.Width;
        size.x = 0.0f;
        size.y = 2.0f * texelSize;
        size.z = 2.0f * texelSize;
        for (y = 0; y < edge; y++) {
            color = colors;
            for (x = 0; x < edge; x++) {
                place.z = 1.0f - (2.0f * x + 1.0f) * texelSize;
                place.y = 1.0f - (2.0f * y + 1.0f) * texelSize;
                place.x = 1.0f;
                function((D3DXVECTOR4 *)color, &place, &size, data);
                color++;
            }
            codec->Encode(y, 0, colors);
        }
        delete codec;
        RELEASE(surface);

        hr = texture->GetCubeMapSurface((D3DCUBEMAP_FACES)1, level, &surface);
        if (FAILED(hr)) {
            goto done;
        }
        hr = lock.Lock(&blt, surface, 0, 0, 0, 0);
        if (FAILED(hr)) {
            goto done;
        }
        codec = CreateCodec(&blt);
        if (!codec) {
            hr = D3DERR_INVALIDCALL;
            goto done;
        }
        codec->MatchFloatChannels();
        size.x = 0.0f;
        size.y = 2.0f * texelSize;
        size.z = 2.0f * texelSize;
        for (y = 0; y < edge; y++) {
            color = colors;
            for (x = 0; x < edge; x++) {
                place.z = (2.0f * x + 1.0f) * texelSize - 1.0f;
                place.y = 1.0f - (2.0f * y + 1.0f) * texelSize;
                place.x = -1.0f;
                function((D3DXVECTOR4 *)color, &place, &size, data);
                color++;
            }
            codec->Encode(y, 0, colors);
        }
        delete codec;
        RELEASE(surface);

        hr = texture->GetCubeMapSurface((D3DCUBEMAP_FACES)2, level, &surface);
        if (FAILED(hr)) {
            goto done;
        }
        hr = lock.Lock(&blt, surface, 0, 0, 0, 0);
        if (FAILED(hr)) {
            goto done;
        }
        codec = CreateCodec(&blt);
        if (!codec) {
            hr = D3DERR_INVALIDCALL;
            goto done;
        }
        codec->MatchFloatChannels();
        size.x = 2.0f * texelSize;
        size.y = 0.0f;
        size.z = 2.0f * texelSize;
        for (y = 0; y < edge; y++) {
            color = colors;
            for (x = 0; x < edge; x++) {
                place.z = (2.0f * y + 1.0f) * texelSize - 1.0f;
                place.y = 1.0f;
                place.x = (2.0f * x + 1.0f) * texelSize - 1.0f;
                function((D3DXVECTOR4 *)color, &place, &size, data);
                color++;
            }
            codec->Encode(y, 0, colors);
        }
        delete codec;
        RELEASE(surface);

        hr = texture->GetCubeMapSurface((D3DCUBEMAP_FACES)3, level, &surface);
        if (FAILED(hr)) {
            goto done;
        }
        hr = lock.Lock(&blt, surface, 0, 0, 0, 0);
        if (FAILED(hr)) {
            goto done;
        }
        codec = CreateCodec(&blt);
        if (!codec) {
            hr = D3DERR_INVALIDCALL;
            goto done;
        }
        codec->MatchFloatChannels();
        size.x = 2.0f * texelSize;
        size.y = 0.0f;
        size.z = 2.0f * texelSize;
        for (y = 0; y < edge; y++) {
            color = colors;
            for (x = 0; x < edge; x++) {
                place.z = 1.0f - (2.0f * y + 1.0f) * texelSize;
                place.y = -1.0f;
                place.x = (2.0f * x + 1.0f) * texelSize - 1.0f;
                function((D3DXVECTOR4 *)color, &place, &size, data);
                color++;
            }
            codec->Encode(y, 0, colors);
        }
        delete codec;
        RELEASE(surface);

        hr = texture->GetCubeMapSurface((D3DCUBEMAP_FACES)4, level, &surface);
        if (FAILED(hr)) {
            goto done;
        }
        hr = lock.Lock(&blt, surface, 0, 0, 0, 0);
        if (FAILED(hr)) {
            goto done;
        }
        codec = CreateCodec(&blt);
        if (!codec) {
            hr = D3DERR_INVALIDCALL;
            goto done;
        }
        codec->MatchFloatChannels();
        size.x = 2.0f * texelSize;
        size.y = 2.0f * texelSize;
        size.z = 0.0f;
        for (y = 0; y < edge; y++) {
            color = colors;
            for (x = 0; x < edge; x++) {
                place.z = 1.0f;
                place.y = 1.0f - (2.0f * y + 1.0f) * texelSize;
                place.x = (2.0f * x + 1.0f) * texelSize - 1.0f;
                function((D3DXVECTOR4 *)color, &place, &size, data);
                color++;
            }
            codec->Encode(y, 0, colors);
        }
        delete codec;
        RELEASE(surface);

        hr = texture->GetCubeMapSurface((D3DCUBEMAP_FACES)5, level, &surface);
        if (FAILED(hr)) {
            goto done;
        }
        hr = lock.Lock(&blt, surface, 0, 0, 0, 0);
        if (FAILED(hr)) {
            goto done;
        }
        codec = CreateCodec(&blt);
        if (!codec) {
            hr = D3DERR_INVALIDCALL;
            goto done;
        }
        codec->MatchFloatChannels();
        size.x = 2.0f * texelSize;
        size.y = 2.0f * texelSize;
        size.z = 0.0f;
        for (y = 0; y < edge; y++) {
            color = colors;
            for (x = 0; x < edge; x++) {
                place.z = -1.0f;
                place.y = 1.0f - (2.0f * y + 1.0f) * texelSize;
                place.x = 1.0f - (2.0f * x + 1.0f) * texelSize;
                function((D3DXVECTOR4 *)color, &place, &size, data);
                color++;
            }
            codec->Encode(y, 0, colors);
        }
        delete codec;
        RELEASE(surface);
    }
    hr = S_OK;

done:
    RELEASE(surface);
    delete[] colors;
    return hr;
}

// D3DXFillVolumeTexture: computes the texels of all levels of a volume texture.
HRESULT __stdcall D3DXFillVolumeTexture(IDirect3DVolumeTexture9 *texture, D3DXFILL3D function,
                                        void *data)
{
    HRESULT hr;
    IDirect3DVolume9 *volume = 0;
    CD3DXVolumeLock lock;

    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }

    UINT levels = texture->GetLevelCount();
    D3DVOLUME_DESC topDesc;
    hr = texture->GetLevelDesc(0, &topDesc);
    if (FAILED(hr)) {
        return hr;
    }
    D3DXCOLOR *colors = new D3DXCOLOR[topDesc.Width];
    if (!colors) {
        hr = E_OUTOFMEMORY;
        goto done;
    }

    for (UINT level = 0; level < levels; level++) {
        D3DVOLUME_DESC desc;
        hr = texture->GetLevelDesc(level, &desc);
        if (FAILED(hr)) {
            goto done;
        }
        texture->GetVolumeLevel(level, &volume);
        D3DX_BLT blt;
        if (level == 0) {
            hr = lock.Lock(&blt, volume, 0, 0, 0, D3DX_LOCK_DISCARD);
        } else {
            hr = lock.Lock(&blt, volume, 0, 0, 0, 0);
        }
        if (FAILED(hr)) {
            goto done;
        }
        CD3DXCodec *codec = CreateCodec(&blt);
        if (!codec) {
            hr = D3DERR_INVALIDCALL;
            goto done;
        }
        codec->MatchFloatChannels();

        int width = desc.Width;
        int height = desc.Height;
        int depth = desc.Depth;
        FLOAT texelWidth = 1.0f / desc.Width;
        FLOAT texelHeight = 1.0f / desc.Height;
        FLOAT texelDepth = 1.0f / desc.Depth;
        D3DXVECTOR3 texelSize(texelWidth, texelHeight, texelDepth);
        for (int z = 0; z < depth; z++) {
            for (int y = 0; y < height; y++) {
                D3DXCOLOR *color = colors;
                for (int x = 0; x < width; x++) {
                    D3DXVECTOR3 place((x + 0.5f) * texelWidth, (y + 0.5f) * texelHeight,
                                      (z + 0.5f) * texelDepth);
                    function((D3DXVECTOR4 *)color, &place, &texelSize, data);
                    color++;
                }
                codec->Encode(y, z, colors);
            }
        }
        delete codec;
        RELEASE(volume);
    }
    hr = S_OK;

done:
    RELEASE(volume);
    delete[] colors;
    return hr;
}

} // extern "C"

// RunTextureShader2D: computes a texel with a texture shader.
void __stdcall RunTextureShader2D(D3DXVECTOR4 *color, const D3DXVECTOR2 *place,
                                  const D3DXVECTOR2 *texelSize, void *data)
{
    const TextureShader *shader = (const TextureShader *)data;
    double inputs[2][4];
    double output[4];

    inputs[0][0] = place->x;
    inputs[0][1] = place->y;
    inputs[1][0] = texelSize->x;
    inputs[1][1] = texelSize->y;
    ExecutePreshader(shader->code, shader->literals, inputs[0], shader->constants, 0, output, 7,
                     shader->constantMask, 0, 3);
    color->x = (FLOAT)output[0];
    color->y = (FLOAT)output[1];
    color->z = (FLOAT)output[2];
    color->w = (FLOAT)output[3];
}

// RunTextureShader3D: computes a texel with a texture shader.
void __stdcall RunTextureShader3D(D3DXVECTOR4 *color, const D3DXVECTOR3 *place,
                                  const D3DXVECTOR3 *texelSize, void *data)
{
    const TextureShader *shader = (const TextureShader *)data;
    double inputs[2][4];
    double output[4];

    inputs[0][0] = place->x;
    inputs[0][1] = place->y;
    inputs[0][2] = place->z;
    inputs[1][0] = texelSize->x;
    inputs[1][1] = texelSize->y;
    inputs[1][2] = texelSize->z;
    ExecutePreshader(shader->code, shader->literals, inputs[0], shader->constants, 0, output, 7,
                     shader->constantMask, 0, 3);
    color->x = (FLOAT)output[0];
    color->y = (FLOAT)output[1];
    color->z = (FLOAT)output[2];
    color->w = (FLOAT)output[3];
}

extern "C" {

// D3DXFillTextureTX: computes the texels of a texture with a texture shader.
HRESULT __stdcall D3DXFillTextureTX(IDirect3DTexture9 *texture, const DWORD *function,
                                    const D3DXVECTOR4 *constants, UINT constantCount)
{
    UINT size = 4;

    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    if (constantCount > 0 && !constants) {
        return D3DERR_INVALIDCALL;
    }

    TextureShader shader;
    HRESULT hr = FindPreshader(function, (const void **)&shader.code,
                               (const void **)&shader.literals);
    if (FAILED(hr)) {
        return hr;
    }

    UINT count = constantCount * 4;
    while (size < count) {
        size *= 2;
    }
    double *numbers = new double[size];
    if (!numbers) {
        return E_OUTOFMEMORY;
    }
    for (UINT i = 0; i < count; i++) {
        numbers[i] = ((const FLOAT *)constants)[i];
    }
    shader.constants = numbers;
    shader.constantMask = size - 1;

    UINT control = _controlfp(0, 0);
    _controlfp(_PC_53, _MCW_PC);
    hr = D3DXFillTexture(texture, RunTextureShader2D, &shader);
    _controlfp(control, _MCW_PC);
    delete[] numbers;
    return hr;
}

// D3DXFillCubeTextureTX: computes the texels of a cube texture with a texture shader.
HRESULT __stdcall D3DXFillCubeTextureTX(IDirect3DCubeTexture9 *texture, const DWORD *function,
                                        const D3DXVECTOR4 *constants, UINT constantCount)
{
    UINT size = 4;

    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    if (constantCount > 0 && !constants) {
        return D3DERR_INVALIDCALL;
    }

    TextureShader shader;
    HRESULT hr = FindPreshader(function, (const void **)&shader.code,
                               (const void **)&shader.literals);
    if (FAILED(hr)) {
        return hr;
    }

    UINT count = constantCount * 4;
    while (size < count) {
        size *= 2;
    }
    double *numbers = new double[size];
    if (!numbers) {
        return E_OUTOFMEMORY;
    }
    for (UINT i = 0; i < count; i++) {
        numbers[i] = ((const FLOAT *)constants)[i];
    }
    shader.constants = numbers;
    shader.constantMask = size - 1;

    UINT control = _controlfp(0, 0);
    _controlfp(_PC_53, _MCW_PC);
    hr = D3DXFillCubeTexture(texture, RunTextureShader3D, &shader);
    _controlfp(control, _MCW_PC);
    delete[] numbers;
    return hr;
}

// D3DXFillVolumeTextureTX: computes the texels of a volume texture with a texture shader.
HRESULT __stdcall D3DXFillVolumeTextureTX(IDirect3DVolumeTexture9 *texture, const DWORD *function,
                                          const D3DXVECTOR4 *constants, UINT constantCount)
{
    UINT size = 4;

    if (!texture) {
        return D3DERR_INVALIDCALL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    if (constantCount > 0 && !constants) {
        return D3DERR_INVALIDCALL;
    }

    TextureShader shader;
    HRESULT hr = FindPreshader(function, (const void **)&shader.code,
                               (const void **)&shader.literals);
    if (FAILED(hr)) {
        return hr;
    }

    UINT count = constantCount * 4;
    while (size < count) {
        size *= 2;
    }
    double *numbers = new double[size];
    if (!numbers) {
        return E_OUTOFMEMORY;
    }
    for (UINT i = 0; i < count; i++) {
        numbers[i] = ((const FLOAT *)constants)[i];
    }
    shader.constants = numbers;
    shader.constantMask = size - 1;

    UINT control = _controlfp(0, 0);
    _controlfp(_PC_53, _MCW_PC);
    hr = D3DXFillVolumeTexture(texture, RunTextureShader3D, &shader);
    _controlfp(control, _MCW_PC);
    delete[] numbers;
    return hr;
}

} // extern "C"
