// image_scale_packed_color.cpp -- the packed color of the Magma library as the engine's color
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../math/core_math.h"

template<class T>
inline T Min(const T A, const T B)
{
    return (A < B) ? A : B;
}

// ScalePackedColor: scales red, green and blue, and keeps alpha (invented name)
FColor ScalePackedColor(DWORD Color, FLOAT Scale)
{
    INT R = (INT)Min((FLOAT)(Color & 0xFF) * Scale, 255.0f);
    INT G = (INT)Min((FLOAT)((Color >> 8) & 0xFF) * Scale, 255.0f);
    INT B = (INT)Min((FLOAT)((Color >> 16) & 0xFF) * Scale, 255.0f);
    BYTE A = (BYTE)(Color >> 24);
    return FColor((BYTE)R, (BYTE)G, (BYTE)B, A);
}

// Scaffolding for LTCG linking, not part of the units.
FColor Driver_1525b0(DWORD Color, FLOAT Scale)
{
    return ScalePackedColor(Color, Scale);
}
