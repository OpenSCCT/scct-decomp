// campaign_leaf_31e8e0.cpp -- method at VA 0x10c1e8e0: clears flag 8 at 0x20 of Info and, when its
// array at 0x30 is not empty and has no null entry, sets it again for kind 0 at 0x18 (with the value
// at 0x4 set and either the free function at VA 0x10ccac40 below 0.9 or the value at 0x2c clear) or
// kind 2 (with the value at 0x4 set); returns 0 when neither the flag nor the value at 0x2c is set,
// and otherwise stores in Result 25 (flag set) or 9 for a type at 0x8 in 0x12..0x29 other than 0x19
// and 0x28, else 0, and returns 1. The object is not read. The class, member, method and parameter
// names are invented; the offsets, the constants and the address are the binary's.

#include "unreal_containers.h"

FLOAT Unk_10ccac40();

class UnkType_10c1e8e0_Info
{
public:
    char unk_0[0x4];
    INT unk_4;
    BYTE unk_8;
    char unk_9[0x18 - 0x9];
    BYTE unk_18;
    char unk_19[0x20 - 0x19];
    DWORD unk_20_0 : 3;
    DWORD unk_20_3 : 1;
    char unk_24[0x2c - 0x24];
    INT unk_2c;
    TArray<INT> unk_30;
};

class UnkType_10c1e8e0
{
public:
    INT Unk_10c1e8e0(UnkType_10c1e8e0_Info* Info, FLOAT& Result);
};

// UnkType_10c1e8e0::Unk_10c1e8e0
INT UnkType_10c1e8e0::Unk_10c1e8e0(UnkType_10c1e8e0_Info* Info, FLOAT& Result)
{
    Info->unk_20_3 = 0;
    if ( Info->unk_30.Num() > 0 )
    {
        UBOOL bAllSet = 1;
        INT i;

        for ( i = 0; i < Info->unk_30.Num(); i++ )
        {
            if ( !Info->unk_30(i) )
            {
                bAllSet = 0;
                break;
            }
        }
        if ( bAllSet )
        {
            if ( Info->unk_18 == 0 )
            {
                if ( Info->unk_4 && ( Unk_10ccac40() < 0.9f || !Info->unk_2c ) )
                {
                    Info->unk_20_3 = 1;
                }
            }
            else if ( Info->unk_18 == 2 && Info->unk_4 )
            {
                Info->unk_20_3 = 1;
            }
        }
    }
    if ( !Info->unk_20_3 && !Info->unk_2c )
    {
        return 0;
    }
    if ( Info->unk_8 > 0x11 && Info->unk_8 < 0x2a )
    {
        if ( Info->unk_8 == 0x28 || Info->unk_8 == 0x19 )
        {
            Result = 0.0f;
            return 1;
        }
        if ( Info->unk_20_3 )
        {
            Result = 25.0f;
            return 1;
        }
        Result = 9.0f;
        return 1;
    }
    Result = 0.0f;
    return 1;
}
