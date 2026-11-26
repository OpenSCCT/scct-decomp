// campaign_leaf_0ab0c0.cpp -- method at VA 0x109ab0c0: returns the valid box from the vector at 0xe8
// less the floats at 0x2c8 and 0x2cc in X and Y, to the vector at 0xe8 plus the floats at 0x2c8,
// 0x2cc and 0x2d0 (a box standing on the point). The class, member and method names are invented;
// the offsets are the binary's.

#include "unreal_math.h"

class UnkType_109ab0c0_Box
{
public:
    UnkType_109ab0c0_Box(const FVector& InMin, const FVector& InMax)
        : unk_0(InMin), unk_c(InMax), unk_18(1)
    {
    }

    FVector unk_0;
    FVector unk_c;
    BYTE unk_18;
};

class UnkType_109ab0c0
{
public:
    UnkType_109ab0c0_Box Unk_109ab0c0();

private:
    char unk_0[0xe8];
    FVector unk_e8;
    char unk_f4[0x2c8 - 0xf4];
    FLOAT unk_2c8;
    FLOAT unk_2cc;
    FLOAT unk_2d0;
};

// UnkType_109ab0c0::Unk_109ab0c0
UnkType_109ab0c0_Box UnkType_109ab0c0::Unk_109ab0c0()
{
    return UnkType_109ab0c0_Box(unk_e8 - FVector(unk_2c8, unk_2cc, 0.0f),
        unk_e8 + FVector(unk_2c8, unk_2cc, unk_2d0));
}
