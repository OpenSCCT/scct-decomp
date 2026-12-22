// versus_light_color.cpp -- between a light's hue, saturation and brightness and its colour
#include "versus_light_color.h"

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

extern FVector *GHSVWhite;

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
    return Lerp(Tint, *GHSVWhite, Saturation / 255.f) * Scale * 255.f;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Color(FTreeItem *Item, FVector *Results, BYTE *Bytes)
{
    Escape(&GHSVWhite);
    Results[0] = Item->RGBToHSV(Results[4]);
    Results[1] = Item->RGBToHSV(Results[5]);
    Results[2] = Item->HSVToRGB(Bytes[0], Bytes[1], Bytes[2]);
    Results[3] = Item->HSVToRGB(Bytes[3], Bytes[4], Bytes[5]);
}
