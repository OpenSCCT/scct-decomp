// beam_emitter_render_link.cpp -- functions a beam emitter calls to draw itself
//
// Link context: these bodies give the calls their register conventions. Each one is recorded in a
// unit of its own at the RVA given above it.
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "beam_emitter_render_types.h"
#include "../object/cache_ids.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
inline FLOAT appFrand() { return rand() * (1.0f / 32767.0f); }

// RVA 0xaf050
__declspec(noinline) FVector FRangeVector::GetRand() const
{
    FLOAT RandomZ = appFrand();
    FLOAT RandomY = appFrand();
    FLOAT RandomX = appFrand();
    return FVector(X.Max + (X.Min - X.Max) * RandomX, Y.Max + (Y.Min - Y.Max) * RandomY,
                   Z.Max + (Z.Min - Z.Max) * RandomZ);
}

// RVA 0x7c470
__declspec(noinline) FCoords FCoords::operator+(const FVector &Point) const
{
    FCoords Result(*this);
    Result.Origin += Point;
    return Result;
}

// RVA 0x40ba0
__declspec(noinline) FVector FVector::RotateAngleAxis(const INT Angle, const FVector &Axis) const
{
    FLOAT S, C;
    GMath.SinCos(Angle, &S, &C);

    const FLOAT XS = Axis.X * S;
    const FLOAT YS = Axis.Y * S;
    const FLOAT ZS = Axis.Z * S;

    const FLOAT OMC = 1.0f - C;

    const FLOAT XY = (Axis.Y * Axis.X) * OMC;
    const FLOAT YZ = (Axis.Z * Axis.Y) * OMC;
    const FLOAT ZX = (Axis.Z * Axis.X) * OMC;

    return FVector(
        ((Axis.X * Axis.X) * OMC + C) * X + (XY - ZS) * Y + (ZX + YS) * Z,
        (XY + ZS) * X + ((Axis.Y * Axis.Y) * OMC + C) * Y + (YZ - XS) * Z,
        (ZX - YS) * X + (YZ + XS) * Y + ((Axis.Z * Axis.Z) * OMC + C) * Z);
}

inline unsigned __int64 MakeCacheID(INT Kind) { return GCacheIdCounter++ * 0x100 + Kind; }

// RVA 0xb29a0
__declspec(noinline) UnnamedClass_b29a0::UnnamedClass_b29a0()
{
    CacheId = MakeCacheID(CID_RenderVertices);
}

// RVA 0x1126e0
__declspec(noinline) FRawIndexBuffer::FRawIndexBuffer()
{
    CacheId = MakeCacheID(CID_RenderIndices);
    Revision = 0;
}
