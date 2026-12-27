// static_textures.h -- the render resources of textures that a package stores
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetTextureInterface, GetWidth, GetHeight, GetFirstMip, GetFormat,
// GetUClamp, GetVClamp, GetUTexture, GetWidthBits, GetHeightBits, GetCubemapInterface, GetFace.
#ifndef VERSUS_MATERIALS_STATIC_TEXTURES_H
#define VERSUS_MATERIALS_STATIC_TEXTURES_H

#include "base_texture.h"

class UCubemap;
class UTexture;

#pragma pack(push, 4)

// 0x14 bytes
class FStaticTexture : public FTexture {
public:
    QWORD CacheId;                          // +0x04
    UTexture *Owner;                        // +0x0c
    INT Revision;                           // +0x10

    FStaticTexture(UTexture *InOwner);
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual FTexture *GetTextureInterface() { return this; }
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT GetFirstMip();
    virtual INT GetNumMips();
    virtual ETextureFormat GetFormat();
    virtual ETexClampMode GetUClamp();
    virtual ETexClampMode GetVClamp();
    virtual void *GetRawTextureData(INT MipIndex);
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Stride, ETextureFormat Format,
        UBOOL ColoredMips);
    virtual void UnloadRawTextureData(INT MipIndex);
    virtual UTexture *GetUTexture() { return Owner; }
    virtual INT GetWidthBits();
    virtual INT GetHeightBits();
};

// 0x14 bytes
class FStaticCubemap : public FCubemap {
public:
    UCubemap *Owner;                        // +0x04
    QWORD CacheId;                          // +0x08
    INT Revision;                           // +0x10

    FStaticCubemap(UCubemap *InOwner);
    virtual QWORD GetCacheId() { return CacheId; }
    virtual INT GetRevision();
    virtual FCubemap *GetCubemapInterface() { return this; }
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT GetFirstMip();
    virtual INT GetNumMips();
    virtual ETextureFormat GetFormat();
    virtual ETexClampMode GetUClamp();
    virtual ETexClampMode GetVClamp();
    virtual FTexture *GetFace(INT FaceIndex);
};

#pragma pack(pop)

#endif
