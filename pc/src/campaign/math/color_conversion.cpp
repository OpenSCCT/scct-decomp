// color_conversion.cpp -- colours as four bytes, as four real numbers and by hue
#include "app_math.h"
#include "core_math.h"
#include "packed_color.h"

// VIEW: part of FPlane, to be joined with core_math.h
struct FDividedPlane : public FPlane {
    FPlane operator/(FLOAT Scale) const;
};

// FPlane::operator/: all four parts divided by a number
FPlane FDividedPlane::operator/(FLOAT Scale) const
{
    FLOAT Inverse = 1.0f / Scale;
    return FPlane(X * Inverse, Y * Inverse, Z * Inverse, W * Inverse);
}

// FColor::Pack is in packed_color.h; the pointer makes the compiler emit it.
extern _WORD (FPackedColor::*const GPackColor)() const = &FPackedColor::Pack;

// FColor::FColor: a colour whose parts are given from 0 to 1
FColor::FColor(const FPlane &P)
    : B(Clamp(appFloor(P.Z * 255.0f), 0, 255)), G(Clamp(appFloor(P.Y * 255.0f), 0, 255)),
      R(Clamp(appFloor(P.X * 255.0f), 0, 255)), A(Clamp(appFloor(P.W * 255.0f), 0, 255))
{
}

// FGetHSV: the colour of a hue, a saturation and a brightness. The name is from Versus.
FPlane FGetHSV(BYTE H, BYTE S, BYTE V)
{
    FPlane Color(0.0f, 0.0f, 0.0f, 1.0f);
    FLOAT Hue = H * 6.0f;
    Hue /= 256.0f;
    INT Sector = (INT)Hue;
    FLOAT Part = Hue - Sector;
    FLOAT Saturation = (255 - S) / 255.0f;
    FLOAT Value = V / 255.0f;
    FLOAT P = Value * (1.0f - Saturation);
    FLOAT Q = Value * (1.0f - Saturation * Part);
    FLOAT T = Value * (1.0f - Saturation * (1.0f - Part));
    switch (Sector) {
    case 0:
        Color.X = Value;
        Color.Y = T;
        Color.Z = P;
        break;
    case 1:
        Color.X = Q;
        Color.Y = Value;
        Color.Z = P;
        break;
    case 2:
        Color.X = P;
        Color.Y = Value;
        Color.Z = T;
        break;
    case 3:
        Color.X = P;
        Color.Y = Q;
        Color.Z = Value;
        break;
    case 4:
        Color.X = T;
        Color.Y = P;
        Color.Z = Value;
        break;
    case 5:
        Color.X = Value;
        Color.Y = P;
        Color.Z = Q;
        break;
    }
    return Color;
}
