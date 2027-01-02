// shared_textures.cpp -- the textures that the shaders of all materials share
#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "d3d_render_device.h"

// FD3DRenderInterface::GetSharedTexture: one of the textures that the level keeps for the shaders. The name is invented.
UTexture *FD3DRenderInterface::GetSharedTexture(INT Index)
{
    if (Index == 21)
        Index = 22;
    return Viewport->Actor->Level->FallBackTextures[Index];
}
