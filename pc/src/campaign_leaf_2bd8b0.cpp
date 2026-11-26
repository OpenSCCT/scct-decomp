// campaign_leaf_2bd8b0.cpp -- free function at VA 0x10bbd8b0: exchanges First and Second when the
// cross product of the unit vector from Origin to the vector First points to with Direction has a
// positive Z. The function, parameter names are invented;
// FVector::SafeNormal is the engine's, and the constant is the binary's.

#include "unreal_math.h"

// Unk_10bbd8b0
void Unk_10bbd8b0(FVector** First, FVector** Second, FVector* Origin, FVector* Direction)
{
    if ( ( ( **First - *Origin ).SafeNormal() ^ *Direction ).Z > 0.0f )
    {
        FVector* Temp = *First;

        *First = *Second;
        *Second = Temp;
    }
}
