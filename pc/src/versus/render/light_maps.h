// light_maps.h -- the light maps of a level
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetTextureInterface, GetWidth, GetHeight, GetFirstMip, GetFormat,
// GetUClamp, GetVClamp, GetUTexture, GetWidthBits, GetHeightBits, GetCompositeTextureInterface,
// GetNumChildren, GetChild.
#ifndef VERSUS_RENDER_LIGHT_MAPS_H
#define VERSUS_RENDER_LIGHT_MAPS_H

#include "../core/containers.h"
#include "../math/core_math.h"
#include "../materials/base_texture.h"
#include "../materials/mipmap.h"

class AActor;
class ULevel;

#pragma pack(push, 4)

// The samples of a surface that one light reaches: 0x34 bytes
struct FLightBitmap {
    AActor *LightActor;                     // +0x00
    TArray<BYTE> Bits;                      // +0x04
    INT unk_10;                             // +0x10
    INT NumRows;                            // +0x14
    INT MinX;                               // +0x18
    INT MinY;                               // +0x1c
    INT MaxX;                               // +0x20
    INT MaxY;                               // +0x24
    INT SizeX;                              // +0x28
    INT SizeY;                              // +0x2c
    INT Stride;                             // +0x30, bytes in one row
};

// The light of one surface: 0xa4 bytes, virtual table 0x303b80
class FLightMap : public FTexture {
public:
    ULevel *Level;                          // +0x04
    INT iTexture;                           // +0x08, its page
    INT iSurf;                              // +0x0c
    INT iZone;                              // +0x10
    INT OffsetX;                            // +0x14, its place in the page
    INT OffsetY;                            // +0x18
    INT SizeX;                              // +0x1c
    INT SizeY;                              // +0x20
    INT Revision;                           // +0x24
    FMatrix WorldToLightMap;                // +0x28
    FVector Base;                           // +0x68
    FVector StepX;                          // +0x74
    FVector StepY;                          // +0x80
    TArray<FLightBitmap> Bitmaps;           // +0x8c
    TArray<AActor *> DynamicLights;         // +0x98

    virtual QWORD GetCacheId() { return 0; }
    virtual INT GetRevision();
    virtual FTexture *GetTextureInterface() { return this; }
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT GetFirstMip() { return 0; }
    virtual INT GetNumMips() { return 1; }
    virtual ETextureFormat GetFormat() { return TEXF_RGBA8; }
    virtual ETexClampMode GetUClamp() { return TC_Clamp; }
    virtual ETexClampMode GetVClamp() { return TC_Clamp; }
    virtual void *GetRawTextureData(INT MipIndex) { return 0; }
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Stride, ETextureFormat Format,
        UBOOL ColoredMips);
    virtual void UnloadRawTextureData(INT MipIndex) {}
    virtual UTexture *GetUTexture() { return 0; }
    virtual INT GetWidthBits();
    virtual INT GetHeightBits();
};

// A page as the level stores it: 0x50 bytes
class FStaticLightMapTexture : public FTexture {
public:
    TLazyArray<BYTE> Mips[2];               // +0x04
    BYTE Format;                            // +0x34
    INT USize;                              // +0x38
    INT VSize;                              // +0x3c
    QWORD CacheId;                          // +0x40
    INT Revision;                           // +0x48
    BYTE UBits;                             // +0x4c
    BYTE VBits;                             // +0x4d

    FStaticLightMapTexture();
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
    virtual UTexture *GetUTexture();
    virtual INT GetWidthBits();
    virtual INT GetHeightBits();
};

// A page of light maps: 0x70 bytes, virtual table 0x303b18. The name is invented.
class FLightMapPage : public FCompositeTexture {
public:
    ULevel *Level;                          // +0x04
    TArray<INT> Children;                   // +0x08, indices into the model's light maps
    FStaticLightMapTexture StaticTexture;   // +0x14
    QWORD CacheId;                          // +0x64
    INT Revision;                           // +0x6c

    FLightMapPage();
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual FCompositeTexture *GetCompositeTextureInterface() { return this; }
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT GetFirstMip() { return 0; }
    virtual INT GetNumMips() { return 1; }
    virtual ETextureFormat GetFormat() { return TEXF_RGBA8; }
    virtual ETexClampMode GetUClamp() { return TC_Wrap; }
    virtual ETexClampMode GetVClamp() { return TC_Wrap; }
    virtual INT GetNumChildren();
    virtual FTexture *GetChild(INT ChildIndex, INT *OutX, INT *OutY);
};

#pragma pack(pop)

#endif
