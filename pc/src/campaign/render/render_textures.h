// render_textures.h -- the textures that the engine hands to a render device
//
// The names of the classes and functions are taken over from Versus or invented. FAuxRenderTarget is the
// name of an allocation tag. Versus asks a virtual function for the cache identifier, Campaign keeps it in the
// base class.
#ifndef CAMPAIGN_RENDER_RENDER_TEXTURES_H
#define CAMPAIGN_RENDER_RENDER_TEXTURES_H

#include "../core/mem_cache.h"
#include "../materials/textures.h"
#include "../math/core_math.h"

#pragma pack(push, 4)

class FCubemap;
class FRenderTarget;
class FTexture;
class FVolumeTexture;

class FBaseTexture {
public:
    QWORD CacheId;          // 0x4

    virtual INT  GetRevision() = 0;                                     // 0
    // Slot 1 answers 0 unless the class keeps a copy of its data. The name is not known.
    virtual INT  VirtualSlot1() { return 0; }                           // 1: 0x74fe0
    // Slot 2 does nothing unless the class keeps a copy of its data. The name is not known.
    virtual void VirtualSlot2(INT, INT) {}                              // 2: 0x74ff0
    // Every texture is a base texture. The name is invented.
    virtual FBaseTexture *GetBaseTexture() { return this; }             // 3: 0x75ad0
    // The texture is not a cube map unless its class says otherwise. The name is from Versus.
    virtual FCubemap *GetCubemap() { return 0; }                        // 4: 0x75ae0
    // The texture is not a flat texture unless its class says otherwise. The name is from Versus.
    virtual FTexture *GetTexture() { return 0; }                        // 5: 0x75af0
    // The texture is not a render target unless its class says otherwise. The name is from Versus.
    virtual FRenderTarget *GetRenderTarget() { return 0; }              // 6: 0x75b00
    // The texture is not a volume texture unless its class says otherwise. The name is from Versus.
    virtual FVolumeTexture *GetVolumeTexture() { return 0; }            // 7: 0x75b10
    virtual INT  GetWidth() = 0;                                        // 8
    virtual INT  GetHeight() = 0;                                       // 9
    virtual INT  GetFirstMip() = 0;                                     // 10
    virtual INT  GetNumMips() = 0;                                      // 11
    virtual ETextureFormat GetFormat() = 0;                             // 12
    virtual ETexClampMode GetUClamp() = 0;                              // 13
    virtual ETexClampMode GetVClamp() = 0;                              // 14
};

// A texture whose texels lie in memory.
class FTexture : public FBaseTexture {
public:
    // The texture is a flat one. The name is from Versus.
    virtual FTexture *GetTexture() { return this; }                     // 0x76a00
    virtual void *GetRawTextureData(INT MipIndex) = 0;                  // 15
    // 16: writes one mip in the asked format
    virtual void GetTextureData(INT MipIndex, void *Dest, INT DestStride, ETextureFormat DestFormat,
                                UBOOL ColorMips) = 0;
    virtual UTexture *GetUTexture() = 0;                                // 17
};

// Six textures.
class FCubemap : public FBaseTexture {
public:
    virtual FCubemap *GetCubemap() { return this; }
    virtual FTexture *GetFace(INT FaceIndex) = 0;                       // 15
};

// A texture of several layers.
class FVolumeTexture : public FBaseTexture {
public:
    virtual FVolumeTexture *GetVolumeTexture() { return this; }
    virtual void *GetRawTextureData() = 0;                              // 15
    virtual INT  GetDepth() = 0;                                        // 16
};

// A texture that the device draws to.
class FRenderTarget : public FBaseTexture {
public:
    // This texture is a render target. The name is from Versus.
    virtual FRenderTarget *GetRenderTarget() { return this; }           // 0x1a5b90
    virtual void OnCached() = 0;                                        // 15
};

// A render target of one size and one format: 0x20 bytes (table 0x110d99b0).
class FAuxRenderTarget : public FRenderTarget {
public:
    UBOOL          bCached;     // 0xc
    INT            Revision;    // 0x10
    INT            Width;       // 0x14
    INT            Height;      // 0x18
    ETextureFormat Format;      // 0x1c

    FAuxRenderTarget(INT InWidth, INT InHeight, ETextureFormat InFormat);   // 0x1a5ff0

    // The device's copy has another revision number than this one, the device has to make it again.
    virtual INT  GetRevision() { return Revision; }                     // 0x1a5120
    // The width of the target. The name is from Versus.
    virtual INT  GetWidth() { return Width; }                           // 0x1a5130
    // The height of the target. The name is from Versus.
    virtual INT  GetHeight() { return Height; }                         // 0x1a5140
    // The texture repeats itself. The name is from Versus.
    virtual ETexClampMode GetUClamp() { return TC_Wrap; }               // 0x1a5150
    // The same for the other direction. The name is from Versus.
    virtual ETexClampMode GetVClamp() { return TC_Wrap; }               // 0x1a5160
    // The format of the texels. The name is from Versus.
    virtual ETextureFormat GetFormat() { return Format; }               // 0x1a5170
    // A render target has one size only. The name is from Versus.
    virtual INT  GetNumMips() { return 1; }                             // 0x1a5180
    // The largest size is there. The name is from Versus.
    virtual INT  GetFirstMip() { return 0; }                            // 0x1a5190
    // The device has made the target. The name is invented.
    virtual void OnCached() { bCached = 1; }                            // 0x1a51a0
};

// A texture of one colour: 0x14 bytes (table 0x110d9a10).
class FSolidColorTexture : public FTexture {
public:
    FColor Color;       // 0xc
    INT    Revision;    // 0x10

    FSolidColorTexture(FColor InColor);                                 // 0x1a7410

    // The device's copy has another revision number than this one, the device has to make it again.
    virtual INT  GetRevision() { return Revision; }                     // 0x1a5070
    // The width of the texture. The name is from Versus.
    virtual INT  GetWidth() { return 1; }                               // 0x1a5080
    // The height of the texture. The name is from Versus.
    virtual INT  GetHeight() { return 1; }                              // 0x1a5090
    // The texture repeats itself. The name is from Versus.
    virtual ETexClampMode GetUClamp() { return TC_Wrap; }               // 0x1a50a0
    // The same for the other direction. The name is from Versus.
    virtual ETexClampMode GetVClamp() { return TC_Wrap; }               // 0x1a50b0
    // The format of the texels. The name is from Versus.
    virtual ETextureFormat GetFormat() { return TEXF_RGBA8; }           // 0x1a50c0
    // There is one size only. The name is from Versus.
    virtual INT  GetNumMips() { return 1; }                             // 0x1a50d0
    // The largest size is there. The name is from Versus.
    virtual INT  GetFirstMip() { return 0; }                            // 0x1a50e0
    // Writes the only texel. The name is from Versus.
    virtual void GetTextureData(INT MipIndex, void *Dest, INT DestStride, ETextureFormat DestFormat,
                                UBOOL ColorMips)                        // 0x1a50f0
    {
        *(FColor *)Dest = Color;
    }
    // The memory of the only texel. The name is from Versus.
    virtual void *GetRawTextureData(INT MipIndex) { return &Color; }    // 0x1a5100
    // No texture object stands behind it. The name is from Versus.
    virtual UTexture *GetUTexture() { return 0; }                       // 0x1a5110
};

#pragma pack(pop)

#endif // CAMPAIGN_RENDER_RENDER_TEXTURES_H
