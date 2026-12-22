// versus_normalization_cubemap.cpp -- a cube map computed from the directions of its texels: its
// six faces and the texels of one face.
//
// Retail stores only the Z component of each length-one direction, in all four channels. The class
// names are invented from that calculation.

#include "versus_normalization_cubemap.h"

extern unsigned __int64 GCacheIdCounter;

// The low eight bits of a cache identifier. The names here are invented.
#define CACHE_KIND_CUBEMAP 0xe0

inline unsigned __int64 NextCacheId(DWORD Kind)
{
    return GCacheIdCounter++ * 256 + Kind;
}

/*
================
FNormalizationCubemapFace::GetTextureData

Fills one mip level. Every texel holds, in all four channels, the Z component of the length-one
direction through its center times 255, clamped to 0..255.
================
*/
void FNormalizationCubemapFace::GetTextureData(INT MipIndex, void *Dest, INT Pitch,
    ETextureFormat Format, UBOOL ColoredMips)
{
    INT MipSize = Size >> MipIndex;
    FVector XStep = XVector / (FLOAT)(MipSize - 1);
    FVector YStep = YVector / (FLOAT)(MipSize - 1);

    for (INT Y = 0; Y < MipSize; Y++) {
        FColor *DestColor = (FColor *)((BYTE *)Dest + Y * Pitch);
        FVector Position = Base + YStep * (Y + 0.5f) + XStep * 0.5f;

        for (INT X = 0; X < MipSize; X++) {
            FLOAT Value = Position.SafeNormal().Z * 255.f;

            *DestColor++ = FColor(Clamp(appFloor(Value), 0, 255), Clamp(appFloor(Value), 0, 255),
                Clamp(appFloor(Value), 0, 255), Clamp(appFloor(Value), 0, 255));
            Position += XStep;
        }
    }
}

/*
================
FNormalizationCubemap::FNormalizationCubemap
================
*/
__declspec(noinline) FNormalizationCubemap::FNormalizationCubemap(INT InSize)
    : Face0(FVector(1.f, 1.f, 1.f), FVector(0.f, 0.f, -2.f), FVector(0.f, -2.f, 0.f), InSize),
      Face1(FVector(-1.f, 1.f, -1.f), FVector(0.f, 0.f, 2.f), FVector(0.f, -2.f, 0.f), InSize),
      Face2(FVector(-1.f, 1.f, -1.f), FVector(2.f, 0.f, 0.f), FVector(0.f, 0.f, 2.f), InSize),
      Face3(FVector(-1.f, -1.f, 1.f), FVector(2.f, 0.f, 0.f), FVector(0.f, 0.f, -2.f), InSize),
      Face4(FVector(-1.f, 1.f, 1.f), FVector(2.f, 0.f, 0.f), FVector(0.f, -2.f, 0.f), InSize),
      Face5(FVector(1.f, 1.f, -1.f), FVector(-2.f, 0.f, 0.f), FVector(0.f, -2.f, 0.f), InSize),
      Size(InSize)
{
    CacheId = NextCacheId(CACHE_KIND_CUBEMAP);
    Revision = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_FNormalizationCubemap(void *Mem, INT Size)
{
    Escape(new(Mem) FNormalizationCubemap(Size));
    Escape(&GMath_Zero);
}
