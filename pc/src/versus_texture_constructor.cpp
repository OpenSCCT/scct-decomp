// versus_texture_constructor.cpp -- the texture constructor
#include "versus_texture_layout.h"

__declspec(nothrow) DOUBLE appSeconds();    // 0x4030

// The render interface of a texture; its constructor is recorded on its own.
#pragma pack(push, 4)
class FStaticTexture : public FTexture {
public:
    FStaticTexture(UTexture *InOwner);      // 0xf3c10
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
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Pitch, ETextureFormat Format,
        UBOOL ColoredMips);
    virtual void UnloadRawTextureData(INT MipIndex);
    virtual UTexture *GetUTexture();

    unsigned __int64 CacheId;
    UTexture *Owner;
    INT Revision;
};
#pragma pack(pop)

extern unsigned __int64 GCacheCounter;

// FAKEMATCH: the original is the constructor at 0xf3c10, which lives in another source file;
// noinline keeps it out of line here.
__declspec(noinline) FStaticTexture::FStaticTexture(UTexture *InOwner)
    : Owner(InOwner)
{
    CacheId = GCacheCounter++ * 256 + 0xe0;
    Revision = 1;
}

// UTexture::UTexture: an empty texture with its render interface.
UTexture::UTexture()
{
    RenderInterface = new(L"new") FStaticTexture(this);
    if (!(GUglyHackFlags & 8)) {
        Format = TEXF_P8;
        Palette = 0;
        UBits = 0;
        VBits = 0;
        USize = 0;
        VSize = 0;
        MipZero = FColor(64, 128, 64, 0);
        MaxColor = FColor(255, 255, 255, 255);
    }
    LastUpdateTime = appSeconds();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_f26e0(void *Mem, void *Mem2)
{
    Escape(&GMalloc);
    Escape(&GCacheCounter);
    Escape(new(Mem) UTexture);
    Escape(new(Mem2) UTexture);
}
