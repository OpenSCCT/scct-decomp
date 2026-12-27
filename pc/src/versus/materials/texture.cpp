// texture.cpp -- what the light maps, static textures and scripted textures
// tell the renderer about themselves
//
// The interface is the one in materials/base_texture.h. Its last two slots, which FTexture adds,
// carry the names d3d/normalization_cubemap.h gives them. The class names are invented.

#include "../static_mesh/static_mesh_arrays.h"
#include "base_texture.h"
#include "texture_layout.h"
#include "../core/app_memzero.h"
#include "../render/render_targets.h"
#include "static_textures.h"
#include "../render/light_maps.h"

#pragma pack(push, 4)

class UScriptedTexture : public UBitmapMaterial {
public:
    BYTE unk_64[0x70 - 0x64];
    INT Revision;                       // +0x70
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

// FLightMap::GetRevision
INT FLightMap::GetRevision()
{
    return Revision;
}

// FLightMap::GetHeight
INT FLightMap::GetHeight()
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

// FStaticLightMapTexture::GetCacheId
unsigned __int64 FStaticLightMapTexture::GetCacheId()
{
    return CacheId;
}

// FStaticLightMapTexture::GetRevision
INT FStaticLightMapTexture::GetRevision()
{
    return Revision;
}

// FStaticLightMapTexture::GetHeight
INT FStaticLightMapTexture::GetHeight()
{
    return VSize;
}

// FStaticLightMapTexture::GetNumMips: an RGBA8 page has no smaller mip.
INT FStaticLightMapTexture::GetNumMips()
{
    return Format == TEXF_RGBA8 ? 1 : 2;
}

// FStaticLightMapTexture::GetFormat
ETextureFormat FStaticLightMapTexture::GetFormat()
{
    return (ETextureFormat)Format;
}

// FStaticLightMapTexture::GetWidthBits
INT FStaticLightMapTexture::GetWidthBits()
{
    return UBits;
}

// FStaticLightMapTexture::GetHeightBits
INT FStaticLightMapTexture::GetHeightBits()
{
    return VBits;
}

BYTE appCeilLogTwo(DWORD N);

// UTexture::Init: texture sizes are powers of two; the mipmap holds zeroes.
void UTexture::Init(INT InUSize, INT InVSize)
{
    USize = UClamp = InUSize;
    VSize = VClamp = InVSize;
    UBits = appCeilLogTwo(USize);
    VBits = appCeilLogTwo(VSize);
    Mips.Empty(0);
    if (Format == TEXF_RGBA8)
        new(Mips) FMipmap(UBits, VBits, USize * VSize * 4);
    else if (Format == TEXF_G16)
        new(Mips) FMipmap(UBits, VBits, USize * VSize * 2);
    else
        new(Mips) FMipmap(UBits, VBits);
    appMemzero(Mips(0).DataArray.Data, Mips(0).DataArray.Num());
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_UTexture_Init(UTexture *A, UTexture *B)
{
    Escape(&GMalloc);
    A->UTexture::Init(256, 128);
    B->UTexture::Init(64, 32);
}

// The link reads the functions below as context. Other sources record them.

// number of bits needed to hold values below N.
extern const BYTE GLogs[256];
__declspec(noinline) BYTE appCeilLogTwo(DWORD Arg)
{
    if (--Arg == (DWORD)-1)
        return 0;
    BYTE Shift = Arg <= 0x10000 ? (Arg > 0x100 ? 8 : 0) : (Arg > 0x1000000 ? 24 : 16);
    return GLogs[Arg >> Shift] + Shift;
}

// FMipmap::FMipmap
__declspec(noinline) FMipmap::FMipmap()
{
}

// FMipmap::FMipmap
__declspec(noinline) FMipmap::FMipmap(BYTE InUBits, BYTE InVBits)
    : FMipmapBase(InUBits, InVBits), DataArray(USize * VSize)
{
}

// FMipmap::FMipmap
__declspec(noinline) FMipmap::FMipmap(BYTE InUBits, BYTE InVBits, INT InSize)
    : FMipmapBase(InUBits, InVBits), DataArray(InSize)
{
}

// TArray<T>::Empty
template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
template void TArray<FMipmap>::Empty(INT Slack);
