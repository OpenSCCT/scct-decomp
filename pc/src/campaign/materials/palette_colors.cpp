// palette_colors.cpp -- UPalette: the same palette found again, its light steps, the colour closest to another one
#include "texture_object.h"
#include "../object/class.h"
#include "../object/object_iterator.h"

// VIEW: part of FColor, to be joined with core_math.h. The comparison takes the other colour by value (0x7c870).
struct FComparedColor : public FColor {
    UBOOL operator!=(FComparedColor Other) const { return Value != Other.Value; }
};

// UPalette::ReplaceWithExisting: another palette of the same package with the same colours takes the place of this
// one, which is deleted. The name is invented.
UPalette *UPalette::ReplaceWithExisting()
{
    for (TObjectIterator<UPalette> It; It; ++It) {
        if (*It != this && It->GetOuter() == GetOuter()) {
            INT i;
            FComparedColor *Color1 = (FComparedColor *)&Colors(0);
            FComparedColor *Color2 = (FComparedColor *)&It->Colors(0);
            for (i = 0; i < 256; i++) {
                if (*Color1++ != *Color2++)
                    break;
            }
            if (i == 256) {
                delete this;
                return *It;
            }
        }
    }
    return this;
}

// UPalette::ArrangeShades: puts the colours of eight ramps of 32 steps next to each other, step by step, and numbers
// them in their alpha. The name is invented.
void UPalette::ArrangeShades()
{
    FColor Arranged[256];
    for (INT i = 0; i < 256; i++)
        Arranged[i] = Colors(0);
    for (INT Ramp = 0; Ramp < 8; Ramp++) {
        INT First = Ramp == 0 ? 1 : Ramp * 32;
        for (INT Step = 0; Step < 28; Step++)
            Arranged[16 + Step * 8 + Ramp] = Colors(First + Step);
    }
    for (INT i = 0; i < 256; i++) {
        Colors(i) = Arranged[i];
        Colors(i).A = i + 16;
    }
    Colors(0).A = 0;
}

// UPalette::BestMatch: the number of the colour that looks most like another one, from the colour First on. Green
// counts twice as much as red, red four times as much as blue.
BYTE UPalette::BestMatch(FColor Color, INT First)
{
    INT BestDelta = 0x7fffffff;
    INT BestGreenDelta = 0x7fffffff;
    INT BestColor = First;
    INT Red = Color.R;
    INT Blue = Color.B;
    INT Green = Color.G;
    for (INT i = First; i < Colors.Num(); i++) {
        FColor *Match = &Colors(i);
        INT GreenDelta = Square(Match->G - Green);
        if (GreenDelta < BestGreenDelta) {
            INT Delta = 4 * (Square(Match->R - Red) + 2 * GreenDelta) + Square(Match->B - Blue);
            if (Delta < BestDelta) {
                BestColor = i;
                BestDelta = Delta;
                BestGreenDelta = (Delta + 7) >> 3;
            }
        }
    }
    return BestColor;
}
