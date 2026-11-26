// campaign_leaf_349ab0.cpp -- method at VA 0x10c49ab0: returns 0 unless the method at VA 0x10bea470
// accepts DeltaTime and Value; then, while flag 2 at 0x468 is set and flag 4 clear, adds DeltaTime to
// the float at 0x47c and, once that is within 5 of the float at 0x458, sets flag 1 (the first time
// also setting flag 1 at 0x41c of every object in the arrays at 0x414 of this and of the object at
// 0x488), and clears flag 2 once it reaches the float at 0x458; returns 1. The class, member,
// method and parameter names are invented; the offsets, the constants and the address are the
// binary's.

#include "unreal_containers.h"

class UnkType_10c49ab0_Member
{
public:
    char unk_0[0x41c];
    DWORD unk_41c_0 : 1;
};

class UnkType_10c49ab0
{
public:
    INT Unk_10bea470(FLOAT DeltaTime, INT Value);
    INT Unk_10c49ab0(FLOAT DeltaTime, INT Value);

private:
    char unk_0[0x414];
    TArray<UnkType_10c49ab0_Member*> unk_414;
    char unk_420[0x458 - 0x420];
    FLOAT unk_458;
    char unk_45c[0x468 - 0x45c];
    DWORD unk_468_0 : 1;
    DWORD unk_468_1 : 1;
    DWORD unk_468_2 : 1;
    char unk_46c[0x47c - 0x46c];
    FLOAT unk_47c;
    char unk_480[0x488 - 0x480];
    UnkType_10c49ab0* unk_488;
};

// UnkType_10c49ab0::Unk_10c49ab0
INT UnkType_10c49ab0::Unk_10c49ab0(FLOAT DeltaTime, INT Value)
{
    INT i;

    if ( !Unk_10bea470(DeltaTime, Value) )
    {
        return 0;
    }
    if ( !unk_468_1 || unk_468_2 )
    {
        return 1;
    }
    unk_47c += DeltaTime;
    if ( unk_47c < unk_458 - 5.0f )
    {
        return 1;
    }
    if ( !unk_468_0 )
    {
        unk_468_0 = 1;
        for ( i = 0; i < unk_414.Num(); i++ )
        {
            unk_414(i)->unk_41c_0 = 1;
        }
        if ( unk_488 )
        {
            for ( i = 0; i < unk_488->unk_414.Num(); i++ )
            {
                unk_488->unk_414(i)->unk_41c_0 = 1;
            }
        }
    }
    if ( unk_47c < unk_458 )
    {
        return 1;
    }
    unk_468_1 = 0;
    return 1;
}
