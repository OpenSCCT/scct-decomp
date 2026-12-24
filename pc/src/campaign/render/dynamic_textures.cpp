// dynamic_textures.cpp -- render targets and textures of one colour
#include "render_textures.h"
#include "canvas_batches.h"

// FAuxRenderTarget::FAuxRenderTarget: describes a target; the device makes it later. The class name is that of the
// allocation tag.
FAuxRenderTarget::FAuxRenderTarget(INT InWidth, INT InHeight, ETextureFormat InFormat)
    : Width(InWidth), Height(InHeight), Format(InFormat)
{
    Revision = 1;
    CacheId = MakeSharedCacheID(CID_DynamicTexture);
}

// FSolidColorTexture::FSolidColorTexture: a texture of one texel. The name is from Versus.
FSolidColorTexture::FSolidColorTexture(FColor InColor) : Color(InColor)
{
    Revision = 1;
    CacheId = MakeSharedCacheID(CID_DynamicTexture);
}
