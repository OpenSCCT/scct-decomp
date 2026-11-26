// campaign_leaf_158ac0.cpp -- method at VA 0x10a58ac0: for each 0x3c-byte entry of the array at
// 0x68 (count at 0x6c), exchanges its first two vertex indices when the cross product of the
// edges from its first vertex, in the vertex array at 0x50, has a negative Z (fixing the winding).
// The class, member and method names are invented; the offsets are the binary's.

#include "unreal_math.h"

class UnkType_10a58ac0_Face
{
public:
    INT unk_0;
    INT unk_4;
    INT unk_8;
    char unk_c[0x3c - 0xc];
};

class UnkType_10a58ac0
{
public:
    void Unk_10a58ac0();

private:
    char unk_0[0x50];
    FVector* unk_50;
    char unk_54[0x68 - 0x54];
    UnkType_10a58ac0_Face* unk_68;
    INT unk_6c;
};

// UnkType_10a58ac0::Unk_10a58ac0
void UnkType_10a58ac0::Unk_10a58ac0()
{
    INT i;

    for ( i = 0; i < unk_6c; i++ )
    {
        FVector Edge1 = unk_50[unk_68[i].unk_4] - unk_50[unk_68[i].unk_0];
        FVector Edge2 = unk_50[unk_68[i].unk_8] - unk_50[unk_68[i].unk_0];

        if ( ( Edge1 ^ Edge2 ).Z < 0.0f )
        {
            INT Temp = unk_68[i].unk_0;

            unk_68[i].unk_0 = unk_68[i].unk_4;
            unk_68[i].unk_4 = Temp;
        }
    }
}
