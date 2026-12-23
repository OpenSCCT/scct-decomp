// shadow_bitmap_material.cpp -- the shadow of an actor as a texture

#include "../build.h"
#include "shadow_bitmap_material.h"
#include "solid_color_texture.h"
#include "static_textures.h"
#include "cubemap.h"
#include "../core/memory_allocator.h"
#include "../../unreal_types.h"

unsigned __int64 GCacheIdCounter;

enum ECacheIDBase {
    CID_RenderTexture = 0xe0
};

// MakeCacheID reserves the low eight bits for the resource kind.
static inline unsigned __int64 MakeCacheID(ECacheIDBase Base)
{
    return GCacheIdCounter++ * 256 + Base;
}

static inline FColor MakeGrey(BYTE Value)
{
    FColor Color;
    Color.B = Value;
    Color.G = Value;
    Color.R = Value;
    Color.A = 255;
    return Color;
}

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

inline void operator delete(void *Data, const TCHAR *)
{
    GMalloc->Free(Data);
}

// UShadowBitmapMaterial::GetRenderInterface uses a single grey texel until the shadow is valid.
FRenderResource *UShadowBitmapMaterial::GetRenderInterface()
{
    static FSolidColorTexture GreyTexture(MakeGrey(127));
    if (Invalid)
        return &GreyTexture;
    return TextureInterfaces[0];
}

/* returns B when A < B, else A when A < C, else C. */
DOUBLE Clamp(DOUBLE A, DOUBLE B, DOUBLE C)
{
	if (A < B)
		return B;
	if (A < C)
		return A;
	return C;
}

FStaticTexture::FStaticTexture(UTexture *InOwner)
    : Owner(InOwner)
{
    CacheId = MakeCacheID(CID_RenderTexture);
    Revision = 1;
}

unsigned __int64 FStaticTexture::GetCacheId()
{
    return CacheId;
}

INT FStaticTexture::GetRevision()
{
    if (Owner->bRealtimeChanged) {
        ++Revision;
        Owner->bRealtimeChanged = 0;
    }
    return Revision;
}

INT FStaticTexture::GetWidth() { return Owner->USize; }

INT FStaticTexture::GetHeight() { return Owner->VSize; }

INT FStaticTexture::GetNumMips() { return Owner->Mips.Num(); }

ETextureFormat FStaticTexture::GetFormat() { return static_cast<ETextureFormat>(Owner->Format); }

ETexClampMode FStaticTexture::GetUClamp() { return static_cast<ETexClampMode>(Owner->UClampMode); }

ETexClampMode FStaticTexture::GetVClamp() { return static_cast<ETexClampMode>(Owner->VClampMode); }

FStaticCubemap::FStaticCubemap(UCubemap *InOwner)
    : Owner(InOwner)
{
    CacheId = MakeCacheID(CID_RenderTexture);
    Revision = 1;
}

INT FStaticCubemap::GetRevision()
{
    if (Owner->bRealtimeChanged) {
        ++Revision;
        Owner->bRealtimeChanged = 0;
    }
    for (INT i = 0; i < 6; ++i) {
        if (Owner->Faces[i] && Owner->Faces[i]->bRealtimeChanged) {
            ++Revision;
            Owner->Faces[i]->bRealtimeChanged = 0;
        }
    }
    return Revision;
}

UCubemap::UCubemap()
{
    CubemapInterface = new(L"new") FStaticCubemap(this);
}

// For a cubemap with faces, dimensions, mip levels and address modes come from face zero.
INT FStaticCubemap::GetWidth()
{
    if (Owner->Faces[0])
        return FStaticTexture(Owner->Faces[0]).GetWidth();
    return 4;
}

INT FStaticCubemap::GetHeight()
{
    if (Owner->Faces[0])
        return FStaticTexture(Owner->Faces[0]).GetHeight();
    return 4;
}

INT FStaticCubemap::GetNumMips()
{
    if (Owner->Faces[0])
        return FStaticTexture(Owner->Faces[0]).GetNumMips();
    return 1;
}

INT FStaticCubemap::GetFirstMip()
{
    if (Owner->Faces[0])
        return FStaticTexture(Owner->Faces[0]).GetFirstMip();
    return 0;
}

ETextureFormat FStaticCubemap::GetFormat()
{
    if (Owner->Faces[0])
        return FStaticTexture(Owner->Faces[0]).GetFormat();
    return TEXF_RGBA8;
}

ETexClampMode FStaticCubemap::GetUClamp()
{
    if (Owner->Faces[0])
        return FStaticTexture(Owner->Faces[0]).GetUClamp();
    return TC_Wrap;
}

ETexClampMode FStaticCubemap::GetVClamp()
{
    if (Owner->Faces[0])
        return FStaticTexture(Owner->Faces[0]).GetVClamp();
    return TC_Wrap;
}

// FSolidColorTexture::FSolidColorTexture assigns the one-texel resource a fresh cache ID.
__declspec(noinline) FSolidColorTexture::FSolidColorTexture(FColor InColor)
    : Color(InColor), Revision(1)
{
    CacheId = MakeCacheID(CID_RenderTexture);
}
