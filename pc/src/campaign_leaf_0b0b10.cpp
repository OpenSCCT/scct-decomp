// campaign_leaf_0b0b10.cpp -- method at VA 0x109b0b10: when the byte at 0x4c is 3, stores at 0x10c
// the vector the method at VA 0x1092e5f0 returns for the value at 0xf4, times the float at 0x2f0.
// Its argument is not read. The class, member, method and parameter names are invented; the
// offsets, the constant and the address are the binary's.

#include "unreal_math.h"

class UnkType_109b0b10_F4
{
public:
    FVector Unk_1092e5f0();

    INT unk_0;
    INT unk_4;
    INT unk_8;
};

class UnkType_109b0b10
{
public:
    void Unk_109b0b10(FLOAT DeltaTime);

private:
    char unk_0[0x4c];
    BYTE unk_4c;
    char unk_4d[0xf4 - 0x4d];
    UnkType_109b0b10_F4 unk_f4;
    char unk_100[0x10c - 0x100];
    FVector unk_10c;
    char unk_118[0x2f0 - 0x118];
    FLOAT unk_2f0;
};

// UnkType_109b0b10::Unk_109b0b10
void UnkType_109b0b10::Unk_109b0b10(FLOAT DeltaTime)
{
    if ( unk_4c == 3 )
    {
        unk_10c = unk_f4.Unk_1092e5f0() * unk_2f0;
    }
}
