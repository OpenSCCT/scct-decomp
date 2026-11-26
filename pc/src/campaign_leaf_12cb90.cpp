// campaign_leaf_12cb90.cpp -- method at VA 0x10a2cb90: when the float at 0xc0 is 1 or -1, adds
// DeltaTime times the float at 0x94 to the float at 0xc8 and clamps it to 0..1. The class, member,
// method and parameter names are invented; Clamp is the engine's, and the offsets are the
// binary's.

#include "unreal_math.h"

class UnkType_10a2cb90
{
public:
    void Unk_10a2cb90(FLOAT DeltaTime);

private:
    char unk_0[0x94];
    FLOAT unk_94;
    char unk_98[0xc0 - 0x98];
    FLOAT unk_c0;
    char unk_c4[0xc8 - 0xc4];
    FLOAT unk_c8;
};

// UnkType_10a2cb90::Unk_10a2cb90
void UnkType_10a2cb90::Unk_10a2cb90(FLOAT DeltaTime)
{
    if ( unk_c0 == 1.0f || unk_c0 == -1.0f )
    {
        unk_c8 += DeltaTime * unk_94;
        unk_c8 = Clamp(unk_c8, 0.0f, 1.0f);
    }
}
