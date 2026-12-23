// light_map_textures.h -- the light maps of a model as textures
//
// Three texture classes stand behind a level's light maps: a page of stored samples (vtable
// 0x10c03ac8), one surface's light map (0x10c03b80) and the page that gathers the light maps of many
// surfaces (0x10c03b18). The class and member names are invented; the interfaces are the ones in
// materials/base_texture.h.
#ifndef VERSUS_RENDER_LIGHT_MAP_TEXTURES_H
#define VERSUS_RENDER_LIGHT_MAP_TEXTURES_H

#include "../core/registration_arrays.h"
#include "../materials/base_texture.h"
#include "../materials/mipmap.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

class ULevel;

// One surface's light map.
class FLightMapTexture : public FTexture {
public:
    ULevel *Level;
    BYTE    unk_8[0x14 - 0x8];
    INT     OffsetX, OffsetY;           // its place in the page
    BYTE    unk_1c[0xa4 - 0x1c];

    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT GetFirstMip();
    virtual INT GetNumMips();
    virtual ETextureFormat GetFormat();
    virtual ETexClampMode GetUClamp();
    virtual ETexClampMode GetVClamp();
    virtual void *GetRawTextureData(INT MipIndex);
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Stride, ETextureFormat Format,
                                UBOOL bColoredMips);
    virtual void UnloadRawTextureData(INT MipIndex);
    virtual UTexture *GetUTexture();
};

class UModel {
public:
    BYTE                     unk_0[0xec];
    TArray<FLightMapTexture> LightMaps;
};

class ULevel {
public:
    BYTE    unk_0[0x13c];
    UModel *Model;
};

class FCompositeTexture : public FBaseTexture {
public:
    virtual INT GetNumChildren() = 0;
    virtual FTexture *GetChild(INT ChildIndex, INT *OutX, INT *OutY) = 0;
};

// A page of light maps.
class FLightMapPage : public FCompositeTexture {
public:
    ULevel     *Level;
    TArray<INT> Children;               // indices into the model's light maps

    virtual FTexture *GetChild(INT ChildIndex, INT *OutX, INT *OutY);
};

// A page of samples the map file stores.
class FStoredLightMapPage : public FTexture {
public:
    TLazyArray<BYTE> Mips[2];

    virtual INT GetFirstMip();
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Stride, ETextureFormat Format,
                                UBOOL bColoredMips);
    virtual void UnloadRawTextureData(INT MipIndex);
};

#endif
