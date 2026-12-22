// versus_texture_resource_accessors.cpp -- what the light maps, static textures and scripted textures
// tell the renderer about themselves
//
// The interface is the one in versus_base_texture.h. Its last two slots, which FTexture adds, carry
// the names versus_normalization_cubemap.h gives them. The class names are invented.
#include "versus_static_mesh_arrays.h"
#include "versus_base_texture.h"

#pragma pack(push, 4)

// Engine.BitmapMaterial, from its first member on. The names are those of the script class.
class UBitmapMaterial {
public:
    BYTE unk_0[0x4c];
    INT USize, VSize;                   // +0x4c
    INT UClamp, VClamp;
    BYTE Format;                        // +0x5c
    BYTE UClampMode, VClampMode;
    BYTE UBits, VBits;                  // +0x5f
    BYTE unk_61[0x64 - 0x61];
};

class UTexture : public UBitmapMaterial {
};

class UScriptedTexture : public UBitmapMaterial {
public:
    BYTE unk_64[0x70 - 0x64];
    INT Revision;                       // +0x70
};

// The surface a texture drawn by script renders to (vtable 0x10c042cc).
class FScriptedTextureTarget : public FRenderTarget {
public:
    virtual INT GetRevision();
    virtual INT GetWidth();
    virtual INT GetHeight();

    UScriptedTexture *Texture;
    unsigned __int64 CacheId;
};

// A texture with its own mips (vtable 0x10c04118).
class FStaticTexture : public FTexture {
public:
    virtual INT GetWidthBits();
    virtual INT GetHeightBits();

    unsigned __int64 CacheId;
    UTexture *Owner;                    // +0x0c
    INT Revision;
};

// One surface's light map (vtable 0x10c03b80).
class FLightMapTexture : public FTexture {
public:
    virtual INT GetRevision();
    virtual INT GetHeight();

    class ULevel *Level;
    INT unk_8;
    INT iSurf;
    INT iZone;
    INT OffsetX, OffsetY;
    INT SizeX, SizeY;                   // +0x1c
    INT Revision;                       // +0x24
};

// A page of samples the map file stores, in two mips of 0x18 bytes each (vtable 0x10c03ac8).
class FStoredLightMapPage : public FTexture {
public:
    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetHeight();
    virtual INT GetNumMips();
    virtual ETextureFormat GetFormat();
    virtual INT GetWidthBits();
    virtual INT GetHeightBits();

    BYTE Mips[2][0x18];
    BYTE Format;                        // +0x34
    INT USize, VSize;                   // +0x38
    unsigned __int64 CacheId;           // +0x40
    INT Revision;                       // +0x48
    BYTE UBits, VBits;                  // +0x4c
};

// A page that gathers the light maps of many surfaces (vtable 0x10c03b18).
class FLightMapPage : public FBaseTexture {
public:
    virtual unsigned __int64 GetCacheId();
    virtual INT GetWidth();

    class ULevel *Level;
    TArray<INT> Children;               // +0x08, indices into the model's light maps
    BYTE Stored[0x50];                  // +0x14, an FStoredLightMapPage
    unsigned __int64 CacheId;           // +0x64
    INT Revision;                       // +0x6c
};

#pragma pack(pop)

// Texels along each side of a page of light maps.
enum { LIGHTMAP_PAGE_SIZE = 512 };      // name invented

// FScriptedTextureTarget::GetRevision
INT FScriptedTextureTarget::GetRevision()
{
    return Texture->Revision;
}

// FScriptedTextureTarget::GetWidth
INT FScriptedTextureTarget::GetWidth()
{
    return Texture->USize;
}

// FScriptedTextureTarget::GetHeight
INT FScriptedTextureTarget::GetHeight()
{
    return Texture->VSize;
}

// FStaticTexture::GetWidthBits
INT FStaticTexture::GetWidthBits()
{
    return Owner->UBits;
}

// FStaticTexture::GetHeightBits
INT FStaticTexture::GetHeightBits()
{
    return Owner->VBits;
}

// FLightMapTexture::GetRevision
INT FLightMapTexture::GetRevision()
{
    return Revision;
}

// FLightMapTexture::GetHeight
INT FLightMapTexture::GetHeight()
{
    return SizeY;
}

// FLightMapPage::GetCacheId
unsigned __int64 FLightMapPage::GetCacheId()
{
    return CacheId;
}

// FLightMapPage::GetWidth: the link uses it for the height too.
INT FLightMapPage::GetWidth()
{
    return LIGHTMAP_PAGE_SIZE;
}

// FStoredLightMapPage::GetCacheId
unsigned __int64 FStoredLightMapPage::GetCacheId()
{
    return CacheId;
}

// FStoredLightMapPage::GetRevision
INT FStoredLightMapPage::GetRevision()
{
    return Revision;
}

// FStoredLightMapPage::GetHeight
INT FStoredLightMapPage::GetHeight()
{
    return VSize;
}

// FStoredLightMapPage::GetNumMips: an RGBA8 page has no smaller mip.
INT FStoredLightMapPage::GetNumMips()
{
    return Format == TEXF_RGBA8 ? 1 : 2;
}

// FStoredLightMapPage::GetFormat
ETextureFormat FStoredLightMapPage::GetFormat()
{
    return (ETextureFormat)Format;
}

// FStoredLightMapPage::GetWidthBits
INT FStoredLightMapPage::GetWidthBits()
{
    return UBits;
}

// FStoredLightMapPage::GetHeightBits
INT FStoredLightMapPage::GetHeightBits()
{
    return VBits;
}
