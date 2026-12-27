// light_map.cpp -- hands the renderer the texels of light map pages
#include "light_map_textures.h"
#include "../engine/engine_globals.h"

struct FRenderCaps {
    BYTE unk_0[0x34];
    INT  unk_34;
};

class UClient {
public:
    BYTE         unk_0[0x98];
    INT          unk_98;
    BYTE         unk_9c[0xa0 - 0x9c];
    FRenderCaps *unk_a0;
};

// FLightMapPage::GetChild
FTexture *FLightMapPage::GetChild(INT ChildIndex, INT *OutX, INT *OutY)
{
    FLightMap *LightMap = &Level->Model->LightMaps(Children(ChildIndex));
    *OutX = LightMap->OffsetX;
    *OutY = LightMap->OffsetY;
    LightMap->Level = Level;
    return LightMap;
}

// FStaticLightMapTexture::GetTextureData
void FStaticLightMapTexture::GetTextureData(INT MipIndex, void *Dest, INT Stride,
                                         ETextureFormat Format, UBOOL bColoredMips)
{
    if (!Mips[MipIndex].Num())
        Mips[MipIndex].Load();
    appMemcpy(Dest, Mips[MipIndex].Data, Mips[MipIndex].Num());
    Mips[MipIndex].TLazyArray<BYTE>::Unload();
}

// FStaticLightMapTexture::UnloadRawTextureData
void FStaticLightMapTexture::UnloadRawTextureData(INT MipIndex)
{
    Mips[MipIndex].TLazyArray<BYTE>::Unload();
}

// FStaticLightMapTexture::GetFirstMip: the client's settings can leave out the larger mip.
INT FStaticLightMapTexture::GetFirstMip()
{
    if (GClient && GClient->unk_98 - GClient->unk_a0->unk_34 / 2 > 0)
        return 1;
    return 0;
}
