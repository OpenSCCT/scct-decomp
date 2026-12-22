// versus_texture_transparency.cpp -- whether a texture needs its alpha channel
#include "versus_texture_layout.h"

// UTexture::IsTransparent: masked and alpha textures do.
UBOOL UTexture::IsTransparent()
{
    if (bMasked || bAlphaTexture)
        return 1;
    return 0;
}
