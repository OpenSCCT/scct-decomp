// campaign_leaf_0d8b30.cpp -- method at VA 0x109d8b30: with Alpha clamped to 0..1, returns Scale
// times Alpha when Blend is 0, times one less Alpha when Invert is set, and otherwise times Limit
// less Alpha. The object is not read. The class, method and parameter names are invented; Clamp is
// the engine's, and the constants are the binary's.

#include "unreal_math.h"

class UnkType_109d8b30
{
public:
    FLOAT Unk_109d8b30(INT Blend, INT Invert, FLOAT Alpha, FLOAT Limit, FLOAT Scale);
};

// UnkType_109d8b30::Unk_109d8b30
FLOAT UnkType_109d8b30::Unk_109d8b30(INT Blend, INT Invert, FLOAT Alpha, FLOAT Limit, FLOAT Scale)
{
    if ( !Blend )
    {
        return Clamp(Alpha, 0.0f, 1.0f) * Scale;
    }
    if ( Invert )
    {
        return ( 1.0 - Clamp(Alpha, 0.0f, 1.0f) ) * Scale;
    }
    return ( Limit - Clamp(Alpha, 0.0f, 1.0f) ) * Scale;
}
