// versus_light_map_update.cpp -- brings one surface's light map up to date and copies it out
#include "versus_light_map_update.h"


enum { CID_LightMap = 0x18 };               // the kind in the low byte of a cache id; name invented

// The cached block: a sum of the static lights in Colors, then a flag for each light it holds.
struct FCachedLightMap {
    void Init(INT InSizeX, INT InSizeY, INT InNumLights)
    {
        SizeX = InSizeX;
        SizeY = InSizeY;
        NumLights = InNumLights;
        unk_14 = 0;
        Colors = (FColor *)(this + 1);
        Added = (UBOOL *)(Colors + SizeX * SizeY);
    }

    FColor *Colors;
    UBOOL  *Added;
    INT     SizeX, SizeY;
    INT     NumLights;
    INT     unk_14;
};

// FLightMapTexture::GetTextureData (class name invented)
void FLightMapTexture::GetTextureData(INT MipIndex, void *Dest, INT Stride, ETextureFormat Format,
                                      UBOOL bColoredMips)
{
    UModel *Model = Level->Model;
    FBspSurf *Surf = &Model->Surfs(iSurf);
    DWORD Index = this - &Model->LightMaps(0);
    UBOOL bChanged = 0;
    QWORD Id = CID_LightMap + (((Index << 8) + iZone) << 8) + Model->Index * (QWORD)0x100000000;
    FMemCache::FCacheItem *Item = 0;

    FCachedLightMap *Cached = (FCachedLightMap *)GCache.Get(Id, Item, 8);
    if (!Cached || Cached->SizeX != SizeX || Cached->SizeY != SizeY
        || Cached->NumLights != Bitmaps.Num()) {
        if (Cached) {
            Item->Unlock();
            GCache.Flush(Id, ~0, 0);
        }
        Cached = (FCachedLightMap *)GCache.Create(
            Id, Item,
            sizeof(FCachedLightMap) + (SizeY * SizeX + Bitmaps.Num()) * sizeof(FColor), 8, 0);
        bChanged = 1;
        if (Cached)
            Cached->Init(SizeX, SizeY, Bitmaps.Num());
    }

    INT i;
    for (i = 0; i < Bitmaps.Num(); i++) {
        if (!Cached->Added[i]) {
            bChanged = 1;
            break;
        }
    }

    if (bChanged) {
        AActor *Zone = Level->GetZoneActor(iZone);
        FColor Ambient(
            FGetHSV(Zone->AmbientHue, Zone->AmbientSaturation, Zone->AmbientBrightness) * 0.5f);
        for (INT Y = 0; Y < SizeY; Y++) {
            FColor *Color = &Cached->Colors[Y * SizeX];
            for (INT X = 0; X < SizeX; X++)
                *Color++ = Ambient;
        }
        for (i = 0; i < Bitmaps.Num(); i++) {
            FMemMark Mark(GSceneMem);
            FLightBitmap *Bitmap = &Bitmaps(i);
            if (Bitmap->LightActor && !Bitmap->LightActor->bDynamicLight
                && Bitmap->LightActor->LightEffect != LE_ESpotShadow) {
                FDynamicLight *Light = Bitmap->LightActor->GetLightRenderData();
                BYTE *Samples = SpreadLightBits(Bitmap, Bitmap->MinX, Bitmap->MinY, Bitmap->MaxX,
                                                Bitmap->MaxY);
                Samples = ShapeLightSamples(Samples, Surf, this, Bitmap, Bitmap->MinX, Bitmap->MinY,
                                            Bitmap->MaxX, Bitmap->MaxY, Light);
                AddLightSamples(Light, Samples, Bitmap->MinX, Bitmap->MinY, Bitmap->MaxX,
                                Bitmap->MaxY, Cached->Colors, SizeX);
                Cached->Added[i] = 1;
            } else {
                Cached->Added[i] = 0;
            }
            Mark.Pop();
        }
    }

    for (INT Y = 0; Y < SizeY; Y++)
        appMemcpy((BYTE *)Dest + Y * Stride, &Cached->Colors[Y * SizeX], SizeX * sizeof(FColor));
    Cached->unk_14 = 0;

    for (i = 0; i < DynamicLights.Num(); i++) {
        FMemMark Mark(GSceneMem);
        DynamicLights(i)->GetLightRenderData();
        Mark.Pop();
    }
    Item->Unlock();

    // FAKEMATCH: the original has assembly somewhere in this function that left no code, in a
    // helper the compiler dropped. Retail keeps `this` in its frame and reads Dest and Stride again
    // for each row, as this compiler does only in a function with an assembly block.
    __asm { }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_1211c0(FLightMapTexture *LightMap)
{
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    LightMap->FLightMapTexture::GetTextureData(0, 0, 0, (ETextureFormat)0, 0);
}
