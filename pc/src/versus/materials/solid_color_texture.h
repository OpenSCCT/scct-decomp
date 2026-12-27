// solid_color_texture.h -- a texture of one texel
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetTextureInterface, GetWidth, GetHeight, GetFirstMip, GetFormat, GetUClamp, GetVClamp,
// GetUTexture, GetCacheId, GetRevision.
#ifndef VERSUS_MATERIALS_SOLID_COLOR_TEXTURE_H
#define VERSUS_MATERIALS_SOLID_COLOR_TEXTURE_H

#include "base_texture.h"
#include "../object/cache_ids.h"
#include "../math/core_math.h"

class UTexture;

#pragma pack(push, 4)

// 0x14 bytes
class FSolidColorTexture : public FTexture {
public:
    FColor Color;                           // +0x04
    INT Revision;                           // +0x08
    QWORD CacheId;                          // +0x0c

    FSolidColorTexture(FColor InColor);
    virtual FTexture *GetTextureInterface() { return this; }
    virtual INT GetWidth() { return 1; }
    virtual INT GetHeight() { return 1; }
    virtual INT GetFirstMip() { return 0; }
    virtual INT GetNumMips() { return 1; }
    virtual ETextureFormat GetFormat() { return TEXF_RGBA8; }
    virtual ETexClampMode GetUClamp() { return TC_Wrap; }
    virtual ETexClampMode GetVClamp() { return TC_Wrap; }
    virtual void *GetRawTextureData(INT MipIndex);
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Stride, ETextureFormat Format,
        UBOOL ColoredMips);
    virtual void UnloadRawTextureData(INT MipIndex) {}
    virtual UTexture *GetUTexture() { return 0; }
    virtual QWORD GetCacheId() { return CacheId; }
    virtual INT GetRevision() { return Revision; }
};

#pragma pack(pop)

#endif
