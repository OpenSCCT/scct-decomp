// color.cpp -- between a light's hue, saturation and brightness and its colour

#include "../build.h"
#include "light_color.h"
#include "../../unreal_types.h"
#include "core_math.h"

// RVA 0x7ac20: saturating per-channel add of two FColors (LTCG: this in EDI,
// hidden return pointer in ESI, argument by value on the stack).

FColor FColor::operator+(FColor C) const
{
    return FColor(
        (BYTE)Clamp((INT)R + (INT)C.R, 0, 255),
        (BYTE)Clamp((INT)G + (INT)C.G, 0, 255),
        (BYTE)Clamp((INT)B + (INT)C.B, 0, 255),
        (BYTE)Clamp((INT)A + (INT)C.A, 0, 255));
}

// RVA 0x99310: scale an FColor by a float brightness (LTCG: this in EDI).

FColor FColor::Brighten(FLOAT Scale) const
{
    INT S = (INT)(Scale * 255.f);
    return FColor(
        (BYTE)Clamp<INT>(R * S / 255, 0, 255),
        (BYTE)Clamp<INT>(G * S / 255, 0, 255),
        (BYTE)Clamp<INT>(B * S / 255, 0, 255),
        (BYTE)Clamp<INT>(A * S / 255, 0, 255));
}

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)

#define max(a, b) (((a) > (b)) ? (a) : (b))
#define min(a, b) (((a) < (b)) ? (a) : (b))

inline FLOAT Clamp(const FLOAT Value, const FLOAT Low, const FLOAT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

template <class T, class U> inline T Lerp(const T &A, const T &B, const U &Alpha)
{
    return A + (B - A) * Alpha;
}

// FTreeItem::RGBToHSV (the name is ours): the hue, saturation and lightness of a colour, each
// from 0 to 255.
__declspec(noinline) FVector FTreeItem::RGBToHSV(FVector Color)
{
    FVector Result(0.f, 0.f, 0.f);
    BYTE Low = (BYTE)min(Color.X, min(Color.Y, Color.Z));
    BYTE High = (BYTE)max(Color.X, max(Color.Y, Color.Z));
    FLOAT Largest = High;
    FLOAT Smallest = Low;
    FLOAT Range = Largest - Smallest;
    FLOAT Sum = Smallest + Largest;
    Result.Z = Sum / 510.f;
    if (High == Low) {
        Result.X = 0.f;
        Result.Y = 0.f;
    } else {
        FLOAT Inverse = 1.f / Range;
        FLOAT Red = (Largest - Color.X) * Inverse;
        FLOAT Green = (Largest - Color.Y) * Inverse;
        FLOAT Blue = (Largest - Color.Z) * Inverse;
        Result.Y = Result.Z <= 0.5f ? Range / Sum : Range / (510.f - Sum);
        if (Color.X == Largest)
            Result.X = 60.f * (6.f + Blue - Green);
        if (Color.Y == Largest)
            Result.X = 60.f * (2.f + Red - Blue);
        if (Color.Z == Largest)
            Result.X = 60.f * (4.f + Green - Red);
        if (Result.X > 360.f)
            Result.X -= 360.f;
    }
    Result.X /= 360.f;
    Result *= 255.f;
    return Result;
}

// FTreeItem::HSVToRGB (the name is ours): the colour of a light from its hue, saturation and
// brightness, from 0 to 255. The function at 0xf22d0 does the same calculation.
__declspec(noinline) FVector FTreeItem::HSVToRGB(BYTE Hue, BYTE Saturation, BYTE Brightness)
{
    FLOAT Scale = Brightness * (1.4f / 255.f);
    Scale = Scale / (0.01f + (FLOAT)sqrt(Scale)) * 0.7f;
    Scale = Clamp(Scale, 0.f, 1.f);
    FVector Tint = Hue < 86 ? FVector((85 - Hue) / 85.f, Hue / 85.f, 0.f)
        : Hue < 171 ? FVector(0.f, (170 - Hue) / 85.f, (Hue - 85) / 85.f)
        : FVector((Hue - 170) / 85.f, 0.f, (255 - Hue) / 84.f);
    return Lerp(Tint, *GMath_One.Vector, Saturation / 255.f) * Scale * 255.f;
}

// Scaffolding for the link, not part of the units.
void Sink(FColor *);
void Driver_7ac20(const FColor *A, FColor B)
{
    FColor Result = *A + B;
    Sink(&Result);
}

void Driver_99310(FColor *Out, const FColor *C, FLOAT F) { *Out = C->Brighten(F); }

void Escape(void *);
void Driver_Color(FTreeItem *Item, FVector *Results, BYTE *Bytes)
{
    Escape((void *)&GMath_One);
    Results[0] = Item->RGBToHSV(Results[4]);
    Results[1] = Item->RGBToHSV(Results[5]);
    Results[2] = Item->HSVToRGB(Bytes[0], Bytes[1], Bytes[2]);
    Results[3] = Item->HSVToRGB(Bytes[3], Bytes[4], Bytes[5]);
}
