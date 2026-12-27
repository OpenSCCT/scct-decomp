// base_texture.h -- the interfaces of the textures that a render interface can use
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetBaseTextureInterface, GetCubemapInterface, GetTextureInterface,
// GetCompositeTextureInterface, GetRenderTargetInterface, GetWidth, GetHeight, GetFirstMip,
// GetFormat, GetUClamp, GetVClamp, GetUTexture, GetFace, GetNumChildren, GetChild.
#ifndef VERSUS_MATERIALS_BASE_TEXTURE_H
#define VERSUS_MATERIALS_BASE_TEXTURE_H

#include "../render/render_resource.h"
#include "texture_format.h"

class FCompositeTexture;
class FCubemap;
class FRenderTarget;
class FTexture;
class UTexture;

// 14 slots
class FBaseTexture : public FRenderResource {
public:
    virtual FBaseTexture *GetBaseTextureInterface() { return this; }
    virtual FCubemap *GetCubemapInterface() { return 0; }
    virtual FTexture *GetTextureInterface() { return 0; }
    virtual FCompositeTexture *GetCompositeTextureInterface() { return 0; }
    virtual FRenderTarget *GetRenderTargetInterface() { return 0; }
    virtual INT GetWidth() = 0;
    virtual INT GetHeight() = 0;
    virtual INT GetFirstMip() = 0;
    virtual INT GetNumMips() = 0;
    virtual ETextureFormat GetFormat() = 0;
    virtual ETexClampMode GetUClamp() = 0;
    virtual ETexClampMode GetVClamp() = 0;
};

// 18 slots. The classes that need them add GetWidthBits and GetHeightBits.
class FTexture : public FBaseTexture {
public:
    virtual void *GetRawTextureData(INT MipIndex) = 0;
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Stride, ETextureFormat Format,
        UBOOL ColoredMips) = 0;
    virtual void UnloadRawTextureData(INT MipIndex) = 0;
    virtual UTexture *GetUTexture() = 0;
};

class FCubemap : public FBaseTexture {
public:
    virtual FTexture *GetFace(INT Face) = 0;
};

// Several textures that share one page
class FCompositeTexture : public FBaseTexture {
public:
    virtual INT GetNumChildren() = 0;
    virtual FTexture *GetChild(INT ChildIndex, INT *OutX, INT *OutY) = 0;
};

class FRenderTarget : public FBaseTexture {
public:
    virtual FRenderTarget *GetRenderTargetInterface() { return this; }
};

#endif
