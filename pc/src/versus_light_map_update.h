// versus_light_map_update.h -- one surface's light map and what the update of its texture uses
//
// Offsets come from the retail code at 0x1211c0. The actor members and the light effect carry the
// names the retail script packages record; the light map's own names are invented.
#ifndef VERSUS_LIGHT_MAP_UPDATE_H
#define VERSUS_LIGHT_MAP_UPDATE_H

#include "versus_registration_arrays.h"
#include "versus_base_texture.h"
#include "versus_mem_mark.h"

typedef unsigned __int64 QWORD;

void appMemcpy(void *Dest, const void *Src, INT Count);

template <class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}

// The engine's cache of variable-size blocks, as in versus_mem_cache.h.
class FMemCache {
public:
    enum { COST_INFINITE = 0x1000000, HASH_COUNT = 16384 };

    struct FCacheItem {
        void Unlock() { Cost -= COST_INFINITE; }

        QWORD Id;
        BYTE *Data;
        _WORD Time;
        BYTE Segment;
        BYTE Extra;
        INT Cost;
        FCacheItem *LinearNext;
        FCacheItem *LinearPrev;
        FCacheItem *HashNext;
    };

    BYTE *Get(QWORD Id, FCacheItem *&Item, INT Alignment);
    BYTE *Create(QWORD Id, FCacheItem *&Item, INT CreateSize, INT Alignment, INT SafetyPad);
    void Flush(QWORD Id, DWORD Mask, DWORD IgnoreLocked);

    static DWORD GHash(DWORD Val) { return (Val ^ (Val >> 12) ^ (Val >> 24)) & (HASH_COUNT - 1); }

    INT Initialized;
    _WORD Time;
    QWORD MruId;
    FCacheItem *MruItem;
    INT unk_14[4];
    FCacheItem *HashItems[HASH_COUNT];
};
extern FMemCache GCache;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(FVector V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane operator*(FLOAT Scale) const { return FPlane(X * Scale, Y * Scale, Z * Scale, W * Scale); }
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(const FPlane &P);
};

FPlane FGetHSV(BYTE H, BYTE S, BYTE V);

enum ELightEffect { LE_ESpotShadow = 0x16 };

class FDynamicLight;

class AActor {
public:
    FDynamicLight *GetLightRenderData();

    BYTE     unk_0[0x2d2];
    BYTE     LightEffect;
    BYTE     unk_2d3[0x2e8 - 0x2d3];
    BITFIELD unk_2e8_b0 : 15;
    BITFIELD bDynamicLight : 1;
    BITFIELD unk_2e8_b16 : 16;
    BYTE     unk_2ec[0x318 - 0x2ec];
    BYTE     AmbientBrightness;             // a zone's own light
    BYTE     AmbientHue;
    BYTE     AmbientSaturation;
};

// The samples of a light map one light reaches: a bit for each.
struct FLightBitmap {
    AActor      *LightActor;
    TArray<BYTE> Bits;
    BYTE         unk_10[0x18 - 0x10];
    INT          MinX, MinY, MaxX, MaxY;
    INT          SizeX, SizeY;
    INT          Stride;                    // bytes in one row
};

struct FBspSurf {
    BYTE unk_0[0x2c];
};

struct FZoneProperties {
    AActor *ZoneActor;
    BYTE    unk_4[0x10 - 0x4];
};

class ULevel;

// One surface's light map.
class FLightMapTexture : public FTexture {
public:
    ULevel              *Level;
    BYTE                 unk_8[0xc - 0x8];
    INT                  iSurf;
    INT                  iZone;
    INT                  OffsetX, OffsetY;  // its place in the page
    INT                  SizeX, SizeY;
    BYTE                 unk_24[0x8c - 0x24];
    TArray<FLightBitmap> Bitmaps;
    TArray<AActor *>     DynamicLights;

    virtual void GetTextureData(INT MipIndex, void *Dest, INT Stride, ETextureFormat Format,
                                UBOOL bColoredMips);
};

class UModel {
public:
    BYTE                     unk_0[0x4];
    DWORD                    Index;
    BYTE                     unk_8[0x94 - 0x8];
    TArray<FBspSurf>         Surfs;
    BYTE                     unk_a0[0xec - 0xa0];
    TArray<FLightMapTexture> LightMaps;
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
BYTE *ShapeLightSamples(BYTE *Samples, FBspSurf *Surf, FLightMapTexture *LightMap,
                        FLightBitmap *Bitmap, INT MinX, INT MinY, INT MaxX, INT MaxY,
                        FDynamicLight *Light);
void AddLightSamples(FDynamicLight *Light, BYTE *Samples, INT MinX, INT MinY, INT MaxX, INT MaxY,
                     FColor *Colors, INT Stride);

#endif
