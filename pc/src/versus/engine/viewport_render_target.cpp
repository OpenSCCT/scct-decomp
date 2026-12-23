// viewport_render_target.cpp -- FViewportRenderTarget::GetCacheId, FViewportRenderTarget::GetWidth,
// FViewportRenderTarget::GetHeight and more

#include "../object/native_class_types.h"
#include "../core/output_device_includes.h"
#include "viewport_types.h"

unsigned __int64 FViewportRenderTarget::GetCacheId()
{
    return CacheId;
}

INT FViewportRenderTarget::GetWidth()
{
    return Viewport->SizeX;
}

INT FViewportRenderTarget::GetHeight()
{
    return Viewport->SizeY;
}

ETextureFormat FViewportRenderTarget::GetFormat()
{
    return Viewport->ColorBytes == 2 ? TEXF_RGB16 : TEXF_RGBA8;
}
