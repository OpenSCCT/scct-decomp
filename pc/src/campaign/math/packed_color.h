// packed_color.h -- a colour in 16 bits
#ifndef CAMPAIGN_MATH_PACKED_COLOR_H
#define CAMPAIGN_MATH_PACKED_COLOR_H

#include "core_math.h"

// VIEW: part of FColor, to be joined with core_math.h
struct FPackedColor : public FColor {
    FPackedColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : FColor(InR, InG, InB, InA) {}

    // Five bits each of red, green and blue. Blue stays where it was. The name is invented.
    _WORD Pack() const                                                                  // 0x75070
    {
        DWORD Color = Value;
        return ((Color >> 8) & 0xf800) + ((Color >> 6) & 0x3e0) + (Color & 0xf8);
    }
};

#endif // CAMPAIGN_MATH_PACKED_COLOR_H
