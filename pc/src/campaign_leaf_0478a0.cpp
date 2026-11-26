// campaign_leaf_0478a0.cpp -- method at VA 0x109478a0: with Delay 25 when the method at VA 0x1093fff0
// accepts (else 15), returns whether the entries the indices at 0x4fc and (when flag 0x80 at 0x814
// is set) 0x504 select in the array at 0x4f0 of the object at 0x3f8 are valid and at least Delay
// older than the float at 0x430 of the object at 0x78. The class, member, method and local names
// are invented; the offsets, the constants and the address are the binary's.

#include "unreal_containers.h"

class UnkType_109478a0_Event
{
public:
    char unk_0[0x10];
    FLOAT unk_10;
    char unk_14[0x64 - 0x14];
};

class UnkType_109478a0_Log
{
public:
    char unk_0[0x4f0];
    TArray<UnkType_109478a0_Event> unk_4f0;
    INT unk_4fc;
    char unk_500[0x504 - 0x500];
    INT unk_504;
};

class UnkType_109478a0_Level
{
public:
    char unk_0[0x430];
    FLOAT unk_430;
};

class UnkType_109478a0
{
public:
    INT Unk_1093fff0();
    INT Unk_109478a0();

private:
    char unk_0[0x78];
    UnkType_109478a0_Level* unk_78;
    char unk_7c[0x3f8 - 0x7c];
    UnkType_109478a0_Log* unk_3f8;
    char unk_3fc[0x814 - 0x3fc];
    BYTE unk_814_0 : 7;
    BYTE unk_814_7 : 1;
};

// UnkType_109478a0::Unk_109478a0
INT UnkType_109478a0::Unk_109478a0()
{
    FLOAT Delay;

    if ( !unk_3f8 )
    {
        return 0;
    }
    Delay = Unk_1093fff0() ? 25.0f : 15.0f;
    if ( unk_814_7 )
    {
        if ( unk_3f8->unk_504 < 0 || unk_3f8->unk_504 >= unk_3f8->unk_4f0.Num()
            || unk_78->unk_430 - unk_3f8->unk_4f0(unk_3f8->unk_504).unk_10 < Delay )
        {
            return 0;
        }
    }
    if ( unk_3f8->unk_4fc < 0 || unk_3f8->unk_4fc >= unk_3f8->unk_4f0.Num()
        || unk_78->unk_430 - unk_3f8->unk_4f0(unk_3f8->unk_4fc).unk_10 < Delay )
    {
        return 0;
    }
    return 1;
}
