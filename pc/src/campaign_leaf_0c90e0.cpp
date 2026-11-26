// campaign_leaf_0c90e0.cpp -- method at VA 0x109c90e0: returns the vector of the three signed
// 16-bit integers at 0x0, 0x2 and 0x4, each scaled by 0.01. The class, member and method names
// are invented; the offsets and the constant are the binary's.

#include "unreal_math.h"

class UnkType_109c90e0
{
public:
    FVector Unk_109c90e0();

private:
    short unk_0;
    short unk_2;
    short unk_4;
};

// UnkType_109c90e0::Unk_109c90e0
FVector UnkType_109c90e0::Unk_109c90e0()
{
    return FVector(unk_0 * 0.01f, unk_2 * 0.01f, unk_4 * 0.01f);
}
