// versus_magma_image_draw_link.cpp -- bodies versus_magma_image_draw.cpp is linked with
#include "versus_magma_image_draw.h"

template <class T> inline T Min(const T A, const T B) { return (A < B) ? A : B; }

// 0x1525b0: a packed color with its three components scaled
__declspec(noinline) FColor ScalePackedColor(DWORD Color, FLOAT Scale)
{
    INT R = (INT)Min((FLOAT)(Color & 0xFF) * Scale, 255.0f);
    INT G = (INT)Min((FLOAT)((Color >> 8) & 0xFF) * Scale, 255.0f);
    INT B = (INT)Min((FLOAT)((Color >> 16) & 0xFF) * Scale, 255.0f);
    BYTE A = (BYTE)(Color >> 24);
    return FColor((BYTE)R, (BYTE)G, (BYTE)B, A);
}

// 0x154450: the product of two colors
__declspec(noinline) FMagmaColor FMagmaColor::operator*(const FMagmaColor &Other) const
{
    return FMagmaColor(B * Other.B, G * Other.G, R * Other.R, A * Other.A);
}
