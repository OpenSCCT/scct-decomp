// texture_sizes.cpp -- how much memory the texels of a texture take, and how it gets that memory
#include "static_textures.h"
#include "texture_bytes.h"

// The function of texture_bytes.h, which the compiler also kept as one of its own.
extern INT (*const GMipBytes)(INT, INT, INT) = &GetMipBytes;

// UTexture::GetDataSize: the bytes of all sizes. The name is invented.
INT UTexture::GetDataSize()
{
    INT Bytes = 0;
    for (INT i = 0; i < Mips.ArrayNum; i++)
        Bytes += GetMipBytes(Format, USize >> i, VSize >> i);
    return Bytes;
}
