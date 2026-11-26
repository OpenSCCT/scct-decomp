// campaign_leaf_35b580.cpp -- method at VA 0x10c5b580: calls the method at VA 0x10c58fc0, divides
// the float at 0x538 by two pi (multiplying by the float reciprocal) and copies the vector at 0xe8
// to 0x548. The class, member and method names are invented; the offsets, the constant and the
// address are the binary's.

#include "unreal_math.h"

class UnkType_10c5b580
{
public:
    void Unk_10c58fc0();
    void Unk_10c5b580();

private:
    char unk_0[0xe8];
    FVector unk_e8;
    char unk_f4[0x538 - 0xf4];
    FLOAT unk_538;
    char unk_53c[0x548 - 0x53c];
    FVector unk_548;
};

// UnkType_10c5b580::Unk_10c5b580
void UnkType_10c5b580::Unk_10c5b580()
{
    Unk_10c58fc0();
    unk_548 = unk_e8;
    unk_538 *= 1.0f / ( 2.0f * 3.1415927f );
}
