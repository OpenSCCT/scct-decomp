// dynamic_actor.cpp -- FDynamicActor: an actor as the renderer sees it

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

enum { LE_ESpotShadow = 22 };       // ELightEffect

struct FDynamicActor
{
    void *Actor;        // 0x00
    INT Revision;       // 0x04
    INT unk_8;
    INT unk_c;          // 0x0c
    BYTE unk_10[0x90 - 0x10];
    FBox BoundingBox;   // 0x90
    BYTE unk_a8[0xc0 - 0xa8];
    INT unk_c0;         // 0xc0
    INT unk_c4;         // 0xc4
    INT unk_c8;
    FBox unk_cc;        // 0xcc
    INT unk_e4;
    INT unk_e8;         // 0xe8
    INT unk_ec;         // 0xec
    INT unk_f0;         // 0xf0
    INT unk_f4;         // 0xf4

    FDynamicActor(void *InActor);
};

// FDynamicActor::FDynamicActor
FDynamicActor::FDynamicActor(void *InActor)
    : Actor(InActor), Revision(-1), unk_c(0), BoundingBox(0), unk_c0(0), unk_c4(0), unk_cc(0), unk_e8(0),
      unk_ec(0), unk_f0(0), unk_f4(0)
{
}

// Bounding box.

inline FLOAT MinF(FLOAT A, FLOAT B) { return (A <= B) ? A : B; }
inline FLOAT MaxF(FLOAT A, FLOAT B) { return (A >= B) ? A : B; }

// FBox::operator+=
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X == 1.0f)
    {
        Min.X = MinF(Min.X, Other.X);
        Min.Y = MinF(Min.Y, Other.Y);
        Min.Z = MinF(Min.Z, Other.Z);
        Max.X = MaxF(Max.X, Other.X);
        Max.Y = MaxF(Max.Y, Other.Y);
        Max.Z = MaxF(Max.Z, Other.Z);
    }
    else
    {
        Max = Other;
        Min = Max;
    }
    return *this;
}

// Kept out of line.
__declspec(noinline) FBox::FBox(const FVector &A, const FVector &B) : Min(A), Max(B)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    *this += A;
    *this += B;
}

class AActor
{
public:
    BYTE unk_0[0x148];
    FLOAT NearPlaneRatio;           // 0x148
    FLOAT EchelonRange;             // 0x14c
    FLOAT SpotHeight;               // 0x150
    FLOAT SpotWidth;                // 0x154
    BYTE unk_158[0x168 - 0x158];
    FLOAT LightBeamFalloffScale;    // 0x168
    BYTE unk_16c[0x2d2 - 0x16c];
    BYTE LightEffect;               // 0x2d2

    FBox GetLightBeamBox();
};

// AActor::GetLightBeamBox
FBox AActor::GetLightBeamBox()
{
    FVector Extent;
    Extent.X = EchelonRange * LightBeamFalloffScale;
    if (LightEffect == LE_ESpotShadow && NearPlaneRatio < 0.99f)
    {
        FLOAT Widening = (1.0f - NearPlaneRatio) * LightBeamFalloffScale + NearPlaneRatio;
        Extent.Y = Widening * SpotWidth;
        Extent.Z = Widening * SpotHeight;
    }
    else
    {
        Extent.Y = SpotWidth;
        Extent.Z = SpotHeight;
    }
    return FBox(FVector(0.f, -Extent.Y, -Extent.Z), Extent);
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_114ad0(FDynamicActor *S, void *O)
{
    Escape(GMath_UnitX.Vector);
    Escape(GMath_Zero.Vector);
    new (S) FDynamicActor(O);
}
FBox Driver_114b90(AActor *A) { return A->GetLightBeamBox(); }
