// versus_light_map_textures.cpp -- hands the renderer the texels of light map pages
#include "versus_light_map_textures.h"
#include "versus_engine_globals.h"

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
    FLightMapTexture *LightMap = &Level->Model->LightMaps(Children(ChildIndex));
    *OutX = LightMap->OffsetX;
    *OutY = LightMap->OffsetY;
    LightMap->Level = Level;
    return LightMap;
}

// FStoredLightMapPage::GetTextureData
void FStoredLightMapPage::GetTextureData(INT MipIndex, void *Dest, INT Stride,
                                         ETextureFormat Format, UBOOL bColoredMips)
{
    if (!Mips[MipIndex].Num())
        Mips[MipIndex].Load();
    appMemcpy(Dest, Mips[MipIndex].Data, Mips[MipIndex].Num());
    Mips[MipIndex].TLazyArray<BYTE>::Unload();
}

// FStoredLightMapPage::UnloadRawTextureData
void FStoredLightMapPage::UnloadRawTextureData(INT MipIndex)
{
    Mips[MipIndex].TLazyArray<BYTE>::Unload();
}

// FStoredLightMapPage::GetFirstMip: the client's settings can leave out the larger mip.
INT FStoredLightMapPage::GetFirstMip()
{
    if (GClient && GClient->unk_98 - GClient->unk_a0->unk_34 / 2 > 0)
        return 1;
    return 0;
}
