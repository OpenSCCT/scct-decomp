// campaign_leaf_086890.cpp -- method at VA 0x10986890: returns half the vector at 0xc less the
// vector at 0x0 (the half extent of a box from its corners). The class, member and method names
// are invented; the offsets and the constant are the binary's.

#include "unreal_math.h"

class UnkType_10986890
{
public:
    FVector Unk_10986890();

private:
    FVector unk_0;
    FVector unk_c;
};

// UnkType_10986890::Unk_10986890
FVector UnkType_10986890::Unk_10986890()
{
    return ( unk_c - unk_0 ) * 0.5f;
}
