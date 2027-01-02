// texture_bytes.h -- how many bytes texels take in each format
#ifndef CAMPAIGN_MATERIALS_TEXTURE_BYTES_H
#define CAMPAIGN_MATERIALS_TEXTURE_BYTES_H

#include "texture_object.h"

// GetTextureBytes: the bytes that a number of texels takes in a format. The name is invented.
// FAKEMATCH: a plain inline function; the compiler calls it in GetDataSize of its own accord.
__declspec(noinline) inline INT GetTextureBytes(INT Format, INT NumTexels)
{
    switch (Format) {
    case TEXF_DXT1:
    case TEXF_P4:
    case TEXT_RGBA32_4:
        return NumTexels / 2;
    case TEXF_RGBA7:
    case TEXF_RGBA8:
        return NumTexels * 4;
    case TEXF_RGB16:
    case TEXF_G16:
    case TEXF_DUDV16:
        return NumTexels * 2;
    case TEXF_RGB8:
        return NumTexels * 3;
    case TEXF_P8:
    case TEXF_DXT3:
    case TEXF_DXT5:
    case TEXF_G8:
    case TEXT_RGBA32_8:
        return NumTexels;
    default:
        return 0;
    }
}

// GetMipBytes: the bytes of one size of a texture. A block of a compressed format has four by four texels. The name is
// invented.
inline INT GetMipBytes(INT Format, INT USize, INT VSize)                     // 0x764a0
{
    if (Format == TEXF_DXT1 || Format == TEXF_DXT3 || Format == TEXF_DXT5) {
        USize = Max(USize, 4);
        VSize = Max(VSize, 4);
    }
    return GetTextureBytes(Format, USize * VSize);
}

#endif // CAMPAIGN_MATERIALS_TEXTURE_BYTES_H
