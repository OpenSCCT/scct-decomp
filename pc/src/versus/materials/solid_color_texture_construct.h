// solid_color_texture_construct.h -- FSolidColorTexture's constructor (0x1129b0), for the functions that have it in line
#ifndef VERSUS_MATERIALS_SOLID_COLOR_TEXTURE_CONSTRUCT_H
#define VERSUS_MATERIALS_SOLID_COLOR_TEXTURE_CONSTRUCT_H

#include "solid_color_texture.h"

inline FSolidColorTexture::FSolidColorTexture(FColor InColor) : Color(InColor), Revision(1)
{
    CacheId = MakeCacheID(CID_RenderTexture);
}

#endif
