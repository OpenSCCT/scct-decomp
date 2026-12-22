// versus_magma_font_draw_link.cpp -- bodies versus_magma_font_draw.cpp is linked with
#include "versus_magma_font_draw.h"

template <class T> inline T Min(const T A, const T B) { return (A < B) ? A : B; }

// FAKEMATCH: the original is UnnamedViewport_152560::ComputeAspectScale, 0x152560, which reads
// both sizes from the object. The two locals only make the caller give up edx over the call.
// The scale that fits a 4:3 page into the screen
__declspec(noinline) FLOAT UnnamedViewport_152560::ComputeAspectScale(INT Width, INT Height)
{
    INT ScreenX = SizeX;
    INT ScreenY = SizeY;
    if ((FLOAT)ScreenX > (FLOAT)ScreenY * (4.0f / 3.0f))
        return (1.0f / (FLOAT)Width) * (FLOAT)ScreenY * (4.0f / 3.0f);
    return (1.0f / (FLOAT)Height) * (FLOAT)ScreenX * (3.0f / 4.0f);
}

// 0x1525b0: a packed color with its three components scaled
__declspec(noinline) FColor ScalePackedColor(DWORD Color, FLOAT Scale)
{
    INT R = (INT)Min((FLOAT)(Color & 0xFF) * Scale, 255.0f);
    INT G = (INT)Min((FLOAT)((Color >> 8) & 0xFF) * Scale, 255.0f);
    INT B = (INT)Min((FLOAT)((Color >> 16) & 0xFF) * Scale, 255.0f);
    BYTE A = (BYTE)(Color >> 24);
    return FColor((BYTE)R, (BYTE)G, (BYTE)B, A);
}
