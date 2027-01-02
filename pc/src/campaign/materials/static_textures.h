// static_textures.h -- what a render device sees of a texture, a cube map and a volume texture
//
// FStaticTexture and FStaticCubemap are names of allocation tags, FStaticVolumeTexture is named after them. The names
// of the functions are those of render_textures.h.
#ifndef CAMPAIGN_MATERIALS_STATIC_TEXTURES_H
#define CAMPAIGN_MATERIALS_STATIC_TEXTURES_H

#include "texture_object.h"
#include "../render/render_textures.h"
#include "../render/render_device.h"
#include "../render/vertex_streams.h"
#include "../engine/client.h"

// VIEW: part of URenderDevice, to be joined with render_device.h. The names are invented.
class UTextureDevice : public URenderDevice {
public:
    virtual void VirtualSlot94() = 0;
    virtual void VirtualSlot95() = 0;
    virtual void VirtualSlot96() = 0;
    virtual void VirtualSlot97() = 0;
    virtual void VirtualSlot98() = 0;
    virtual void VirtualSlot99() = 0;
    virtual void VirtualSlot100() = 0;
    virtual void VirtualSlot101() = 0;
    virtual void VirtualSlot102() = 0;
    virtual void VirtualSlot103() = 0;
    virtual void VirtualSlot104() = 0;
    virtual void VirtualSlot105() = 0;
    virtual void VirtualSlot106() = 0;
    virtual void VirtualSlot107() = 0;
    virtual void VirtualSlot108() = 0;
    virtual void VirtualSlot109() = 0;
    virtual void VirtualSlot110() = 0;
    virtual void LoadTexture(FBaseTexture *Texture) = 0;                                // 111
    virtual void VirtualSlot112() = 0;
    virtual void UnloadTexture(FBaseTexture *Texture) = 0;                              // 113
    virtual UBOOL UpdateTexture(FBaseTexture *Texture, INT Option1, INT Option2) = 0;   // 114
};

// The cache identifier of an object. The name is invented.
inline QWORD MakeObjectCacheID(ECacheIDBase Base, UObject *Object)
{
    return (Object ? (QWORD)Object->GetIndex() : 0) * 256 + Base;
}

#pragma pack(push, 4)

// A texture as a render device sees it: 0x14 bytes (table 0x110c0eb0).
class FStaticTexture : public FTexture {
public:
    UTexture *Texture;      // 0xc
    INT       Revision;     // 0x10

    FStaticTexture(UTexture *InTexture) : Texture(InTexture)                            // 0x77ba0
    {
        CacheId = MakeObjectCacheID(CID_DynamicTexture, InTexture);
        Revision = 1;
    }

    virtual INT GetRevision();                                                          // 0: 0x74410
    virtual INT VirtualSlot1();                                                         // 1: 0x74490
    virtual INT GetWidth() { return Texture->USize; }                                   // 8: 0x74430
    virtual INT GetHeight() { return Texture->VSize; }                                  // 9: 0x74440
    virtual INT GetFirstMip();                                                          // 10: 0x75b20
    virtual INT GetNumMips() { return Texture->Mips.ArrayNum; }                         // 11: 0x75b50
    virtual ETextureFormat GetFormat() { return (ETextureFormat)Texture->Format; }      // 12: 0x74450
    virtual ETexClampMode GetUClamp() { return (ETexClampMode)Texture->UClampMode; }    // 13: 0x74460
    virtual ETexClampMode GetVClamp() { return (ETexClampMode)Texture->VClampMode; }    // 14: 0x74470
    virtual void *GetRawTextureData(INT MipIndex);                                      // 15: 0x75b60
    virtual void GetTextureData(INT MipIndex, void *Dest, INT DestStride, ETextureFormat DestFormat,
                                UBOOL ColorMips);                                       // 16: 0x76a10
    virtual UTexture *GetUTexture() { return Texture; }                                 // 17: 0x74480
};

// A cube map as a render device sees it: 0x14 bytes (table 0x110c0de8).
class FStaticCubemap : public FCubemap {
public:
    UCubemap *Cubemap;      // 0xc
    INT       Revision;     // 0x10

    FStaticCubemap(UCubemap *InCubemap) : Cubemap(InCubemap)                            // 0x77170
    {
        CacheId = MakeObjectCacheID(CID_DynamicTexture, InCubemap);
        Revision = 1;
    }

    virtual INT GetRevision();                                                          // 0: 0x744b0
    virtual INT VirtualSlot1();                                                         // 1: 0x745b0
    virtual INT GetWidth();                                                             // 8: 0x77bf0
    virtual INT GetHeight();                                                            // 9: 0x77c60
    virtual INT GetFirstMip();                                                          // 10: 0x77d40
    virtual INT GetNumMips();                                                           // 11: 0x77cd0
    virtual ETextureFormat GetFormat();                                                 // 12: 0x77da0
    virtual ETexClampMode GetUClamp();                                                  // 13: 0x77e10
    virtual ETexClampMode GetVClamp();                                                  // 14: 0x77e70
    virtual FTexture *GetFace(INT FaceIndex);                                           // 15: 0x75bc0
};

// A volume texture as a render device sees it: 0x14 bytes (table 0x110c0e28).
class FStaticVolumeTexture : public FVolumeTexture {
public:
    UVolumeTexture *Texture;    // 0xc
    INT             Revision;   // 0x10

    FStaticVolumeTexture(UVolumeTexture *InTexture) : Texture(InTexture)                // 0x771c0
    {
        CacheId = MakeObjectCacheID(CID_DynamicTexture, InTexture);
        Revision = 1;
    }

    virtual INT GetRevision() { return Revision; }                                      // 0: 0x745d0
    virtual INT GetWidth() { return Texture->USize; }                                   // 8: 0x745e0
    virtual INT GetHeight() { return Texture->VSize; }                                  // 9: 0x745f0
    virtual INT GetFirstMip() { return 0; }                                             // 10: 0x74620
    virtual INT GetNumMips() { return 1; }                                              // 11: 0x74610
    virtual ETextureFormat GetFormat() { return (ETextureFormat)Texture->Format; }      // 12: 0x74630
    virtual ETexClampMode GetUClamp() { return (ETexClampMode)Texture->UClampMode; }    // 13: 0x74640
    virtual ETexClampMode GetVClamp() { return (ETexClampMode)Texture->VClampMode; }    // 14: 0x74650
    virtual void *GetRawTextureData();                                                  // 15: 0x75c30
    virtual INT GetDepth() { return Texture->WSize; }                                   // 16: 0x74600
    virtual UTexture *GetUTexture() { return Texture; }                                 // 17: 0x77210
};

#pragma pack(pop)

#endif // CAMPAIGN_MATERIALS_STATIC_TEXTURES_H
