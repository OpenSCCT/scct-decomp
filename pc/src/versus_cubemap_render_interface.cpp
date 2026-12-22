// versus_cubemap_render_interface.cpp -- UCubemap::GetRenderInterface
#include "versus_static_textures.h"

// Engine.Cubemap from its last members on. The whole class is in versus_cubemap.h, which leaves the
// override out.
class UCubemap {
public:
    virtual FBaseTexture *GetRenderInterface();     // slot 35

    BYTE unk_4[0xc0 - 0x4];
    UTexture *Faces[6];                             // +0xc0
    FStaticCubemap *CubemapInterface;               // +0xd8
};

// UCubemap::GetRenderInterface
FBaseTexture *UCubemap::GetRenderInterface()
{
    return CubemapInterface;
}
