// render_targets.h -- the render targets of the engine
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetWidth, GetHeight, GetFirstMip, GetFormat, GetUClamp, GetVClamp.
#ifndef VERSUS_RENDER_RENDER_TARGETS_H
#define VERSUS_RENDER_RENDER_TARGETS_H

#include "../materials/base_texture.h"

class UScriptedTexture;
class UViewport;

#pragma pack(push, 4)

// The target of a texture that the script draws: 0x10 bytes. The name is invented.
class FScriptedTextureTarget : public FRenderTarget {
public:
    UScriptedTexture *Texture;              // +0x04
    QWORD CacheId;                          // +0x08

    FScriptedTextureTarget(UScriptedTexture *InTexture);
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT GetFirstMip();
    virtual INT GetNumMips();
    virtual ETextureFormat GetFormat();
    virtual ETexClampMode GetUClamp();
    virtual ETexClampMode GetVClamp();
};

// The target of a window: 0x10 bytes. The name is invented.
class FViewportRenderTarget : public FRenderTarget {
public:
    UViewport *Viewport;                    // +0x04
    QWORD CacheId;                          // +0x08

    FViewportRenderTarget(UViewport *InViewport);
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT GetFirstMip();
    virtual INT GetNumMips();
    virtual ETextureFormat GetFormat();
    virtual ETexClampMode GetUClamp();
    virtual ETexClampMode GetVClamp();
};

#pragma pack(pop)

#endif
