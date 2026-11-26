// campaign_leaf_2d57f0.cpp -- method at VA 0x10bd57f0: calls the method at VA 0x10a93130,
// multiplies the float at 0x2c4 by the float at 0x194 and copies the vector at 0xe8 to 0x2b4.
// The class, member and method names are invented; the offsets and the address are the binary's.

#include "unreal_math.h"

class UnkType_10bd57f0
{
public:
    void Unk_10a93130();
    void Unk_10bd57f0();

private:
    char unk_0[0xe8];
    FVector unk_e8;
    char unk_f4[0x194 - 0xf4];
    FLOAT unk_194;
    char unk_198[0x2b4 - 0x198];
    FVector unk_2b4;
    char unk_2c0[0x2c4 - 0x2c0];
    FLOAT unk_2c4;
};

// UnkType_10bd57f0::Unk_10bd57f0
void UnkType_10bd57f0::Unk_10bd57f0()
{
    Unk_10a93130();
    unk_2b4 = unk_e8;
    unk_2c4 *= unk_194;
}
