// versus_light_map_texture_bits.cpp -- the logarithms of a light map's dimensions
//
// The class name is invented. The slot names are those of versus_normalization_cubemap.h.
#include "versus_base_texture.h"

BYTE appCeilLogTwo(DWORD Arg);          // 0x12050

// One surface's light map (vtable 0x10c03b80).
class FLightMapTexture : public FTexture {
public:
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
    virtual INT GetWidthBits();
    virtual INT GetHeightBits();

    class ULevel *Level;
    INT unk_8;
    INT iSurf;
    INT iZone;
    INT OffsetX, OffsetY;
    INT SizeX, SizeY;                   // +0x1c
};

// FLightMapTexture::GetWidthBits
INT FLightMapTexture::GetWidthBits()
{
    return appCeilLogTwo(SizeX);
}

// FLightMapTexture::GetHeightBits
INT FLightMapTexture::GetHeightBits()
{
    return appCeilLogTwo(SizeY);
}

// Scaffolding for the link, not part of the units. Only the vtable reaches them in retail.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_LightMapBits(void *Mem)
{
    Escape(new (Mem) FLightMapTexture);
}
