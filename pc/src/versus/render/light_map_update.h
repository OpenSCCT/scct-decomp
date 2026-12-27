// light_map_update.h -- one surface's light map and what the update of its texture uses
//
// Offsets come from the retail code at 0x1211c0. The actor members and the light effect carry the
// names the retail script packages record; the light map's own names are invented.
#ifndef VERSUS_RENDER_LIGHT_MAP_UPDATE_H
#define VERSUS_RENDER_LIGHT_MAP_UPDATE_H

#include "../build.h"
#include "../core/registration_arrays.h"
#include "../materials/base_texture.h"
#include "../core/mem_mark.h"
#include "../math/core_math.h"
#include "../core/mem_cache.h"
#include "../actor/actor.h"
#include "light_maps.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

template <class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}

FPlane FGetHSV(BYTE H, BYTE S, BYTE V);

enum ELightEffect { LE_ESpotShadow = 0x16 };

class FDynamicLight;

struct FBspSurf {
    BYTE unk_0[0x2c];
};

struct FZoneProperties {
    AActor *ZoneActor;
    BYTE    unk_4[0x10 - 0x4];
};

class ULevel;

class UModel {
public:
    BYTE                     unk_0[0x4];
    DWORD                    Index;
    BYTE                     unk_8[0x94 - 0x8];
    TArray<FBspSurf>         Surfs;
    BYTE                     unk_a0[0xec - 0xa0];
    TArray<FLightMap> LightMaps;
    BYTE                     unk_f8[0x114 - 0xf8];
    TArray<FZoneProperties>  Zones;
};

class ULevel {
public:
    // The actor that describes a zone: the level's own where the zone has none.
    AActor *GetZoneActor(INT iZone)
    {
        AActor *Actor = iZone < Model->Zones.Num() ? Model->Zones(iZone).ZoneActor : 0;
        if (!Actor)
            return Actors(0);
        return Actor;
    }

    BYTE             unk_0[0x2c];
    TArray<AActor *> Actors;
    BYTE             unk_38[0x13c - 0x38];
    UModel          *Model;
};

// The light a light actor gives this frame.
class FDynamicLight {
public:
    AActor *Actor;
    INT     Revision;
    FPlane  Color;
};

BYTE *SpreadLightBits(FLightBitmap *Bitmap, INT MinX, INT MinY, INT MaxX, INT MaxY);
BYTE *ShapeLightSamples(BYTE *Samples, FBspSurf *Surf, FLightMap *LightMap,
                        FLightBitmap *Bitmap, INT MinX, INT MinY, INT MaxX, INT MaxY,
                        FDynamicLight *Light);
void AddLightSamples(FDynamicLight *Light, BYTE *Samples, INT MinX, INT MinY, INT MaxX, INT MaxY,
                     FColor *Colors, INT Stride);

#endif
