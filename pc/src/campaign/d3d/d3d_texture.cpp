// d3d_texture.cpp -- the device's copies of the engine's textures
#include "d3d_format_bits.h"
#include "d3d_resources.h"

// FD3DTexture::GetFormat: chooses the format of the device for a texture of the engine. The name is invented.
void FD3DTexture::GetFormat(FBaseTexture *Source, ETextureFormat &SourceFormat, ETextureFormat &DestFormat,
                            D3DFORMAT &DeviceFormat)
{
    ETextureFormat Format = Source->GetFormat();
    SourceFormat = Format;
    if (Format == TEXF_P8 || Format == TEXF_G8 || Format == TEXF_G16 || Format == TEXF_RGBA7 || Format == TEXF_P4
        || Format == TEXT_RGBA32_4 || Format == TEXT_RGBA32_8)
        Format = TEXF_RGBA8;
    DestFormat = Format;
    DeviceFormat = Format == TEXF_RGBA8 ? D3DFMT_A8R8G8B8
                 : Format == TEXF_DXT1 ? D3DFMT_DXT1
                 : Format == TEXF_DXT3 ? D3DFMT_DXT3
                 : Format == TEXF_DXT5 ? D3DFMT_DXT5
                 : Format == TEXF_RGB16 ? D3DFMT_R5G6B5
                 : Format == TEXF_DUDV16 ? D3DFMT_V8U8
                 : D3DFMT_UNKNOWN;
}

// GetTexelAddress: the address of a texel, or of the block that holds it. The name is invented.
BYTE *GetTexelAddress(BYTE *Data, ETextureFormat Format, INT Pitch, INT X, INT Y)
{
    switch (Format) {
    case TEXF_DXT1:
        return Data + Y / 4 * Pitch + X * 2;
    case TEXF_DXT3:
    case TEXF_DXT5:
        return Data + Y / 4 * Pitch + X * 4;
    case TEXF_RGBA7:
    case TEXF_RGBA8:
        return Data + Y * Pitch + X * 4;
    case TEXF_RGB8:
    case TEXF_RRRGGGBBB:
        return Data + Y * Pitch + X * 3;
    case TEXF_RGB16:
    case TEXF_G16:
        return Data + Y * Pitch + X * 2;
    case TEXF_P4:
    case TEXT_RGBA32_4:
        return Data + Y * Pitch + X / 2;
    case TEXF_P8:
    case TEXF_G8:
    case TEXT_RGBA32_8:
        return Data + Y * Pitch + X;
    case TEXF_NODATA:
        return Data;
    case TEXF_DUDV16:
        return Data;
    default:
        return Data;
    }
}

// FD3DTexture::GetSize: the bytes that all mips of the texture take. The name is from Versus.
INT FD3DTexture::GetSize()
{
    INT Size = 0;
    if (VolumeTexture) {
        Size = USize * GetFormatBits(Format) / 8 * NumMips * VSize;
    } else {
        for (INT Mip = FirstMip; Mip < NumMips; Mip++)
            Size += (USize >> Mip) * GetFormatBits(Format) / 8 * (VSize >> Mip);
    }
    return CubeTexture ? Size * 6 : Size;
}

// FD3DTexture::Flush: gives the surfaces and textures back. The name is from Versus.
void FD3DTexture::Flush()
{
    CachedRevision--;
    if (RenderTarget)
        RenDev->ForgetRenderTarget(&Texture);
    if (RenderTarget)
        RenderTarget->Release();
    if (DepthBuffer)
        DepthBuffer->Release();
    RenderTarget = 0;
    DepthBuffer = 0;
    if (CubeTexture) {
        CubeTexture->Release();
        CubeTexture = 0;
    }
    if (Texture) {
        Texture->Release();
        Texture = 0;
    }
    if (VolumeTexture)
        VolumeTexture->Release();
    VolumeTexture = 0;
}
