// versus_actor_sprite_render_link.cpp -- link context for versus_actor_sprite_render.cpp: the small
// functions it calls that take their arguments in registers
#include "versus_actor_sprite_render.h"

// FRenderInterface::EnableLighting, 0x68e00
void FRenderInterface::EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Unused, UBOOL Modulate,
                                      UBOOL LightingOnly, FSphere LightSphere)
{
    Target->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
}

// FCoronaVertexStream::FCoronaVertexStream, 0x117f30
FCoronaVertexStream::FCoronaVertexStream()
{
    CacheId = MakeCacheID(0xe1);
}
