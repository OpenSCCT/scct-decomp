// campaign_leaf_3917c0.cpp -- free function at VA 0x10c917c0: returns the red, green and blue of
// Color times Scale and Alpha times AlphaScale, each over 255 (a colour as four floats). The class,
// member, function and parameter names are invented; FColor is the engine's, and the constant is
// the binary's.

#include "unreal_math.h"

class UnkType_10c917c0
{
public:
    UnkType_10c917c0()
    {
    }
    UnkType_10c917c0(FLOAT X, FLOAT Y, FLOAT Z, FLOAT W) : unk_0(X), unk_4(Y), unk_8(Z), unk_c(W)
    {
    }

    UnkType_10c917c0& operator*=(FLOAT Scale)
    {
        unk_0 *= Scale;
        unk_4 *= Scale;
        unk_8 *= Scale;
        unk_c *= Scale;
        return *this;
    }

    FLOAT unk_0;
    FLOAT unk_4;
    FLOAT unk_8;
    FLOAT unk_c;
};

// Unk_10c917c0
UnkType_10c917c0 Unk_10c917c0(const FColor& Color, BYTE Alpha, FLOAT Scale, FLOAT AlphaScale)
{
    UnkType_10c917c0 Result;

    Result = UnkType_10c917c0(Color.R * Scale, Color.G * Scale, Color.B * Scale, Alpha * AlphaScale);
    Result *= 1.0f / 255.0f;
    return Result;
}
