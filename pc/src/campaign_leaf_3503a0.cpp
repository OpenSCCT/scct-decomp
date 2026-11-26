// campaign_leaf_3503a0.cpp -- method at VA 0x10c503a0: finds the first entry of the array at 0x2c of
// the object at 0x44 of the object at 0x38 of the object at 0x7c that has an object at 0x190; saves
// that object's state at 0x160 in its 0x14c and stores in it the inverse and the value of flag 1
// at 0x404, the float at 0xc4 over the float at 0x400 clamped to 0..1 (0 when the divisor is not
// above 1.1920929e-7), and two zeroes. The class, member and method names are invented; Clamp is
// the engine's, and the offsets and the constants are the binary's.

#include "unreal_math.h"
#include "unreal_containers.h"

class UnkType_10c503a0_State
{
public:
    INT unk_0;
    INT unk_4;
    FLOAT unk_8;
    INT unk_c;
    INT unk_10;
};

class UnkType_10c503a0_Target
{
public:
    // Saves the state at 0x160 in 0x14c and starts a new one (inline; the name is invented).
    void PushState(INT First, INT Second, FLOAT Alpha)
    {
        unk_14c = unk_160;
        unk_160.unk_0 = First;
        unk_160.unk_4 = Second;
        unk_160.unk_8 = Alpha;
        unk_160.unk_c = 0;
        unk_160.unk_10 = 0;
    }

    char unk_0[0x14c];
    UnkType_10c503a0_State unk_14c;
    UnkType_10c503a0_State unk_160;
};

class UnkType_10c503a0_Entry
{
public:
    char unk_0[0x190];
    UnkType_10c503a0_Target* unk_190;
};

class UnkType_10c503a0_List
{
public:
    char unk_0[0x2c];
    TArray<UnkType_10c503a0_Entry*> unk_2c;
};

class UnkType_10c503a0_Game
{
public:
    char unk_0[0x44];
    UnkType_10c503a0_List* unk_44;
};

class UnkType_10c503a0_Level
{
public:
    char unk_0[0x38];
    UnkType_10c503a0_Game* unk_38;
};

class UnkType_10c503a0
{
public:
    void Unk_10c503a0();

private:
    char unk_0[0x7c];
    UnkType_10c503a0_Level* unk_7c;
    char unk_80[0xc4 - 0x80];
    FLOAT unk_c4;
    char unk_c8[0x400 - 0xc8];
    FLOAT unk_400;
    DWORD unk_404_0 : 1;
};

// UnkType_10c503a0::Unk_10c503a0
void UnkType_10c503a0::Unk_10c503a0()
{
    INT i;

    for ( i = 0; i < unk_7c->unk_38->unk_44->unk_2c.Num(); i++ )
    {
        UnkType_10c503a0_Entry* Entry = unk_7c->unk_38->unk_44->unk_2c(i);

        if ( Entry && Entry->unk_190 )
        {
            FLOAT Alpha = unk_400 > 1.1920929e-07f ? Clamp(unk_c4 / unk_400, 0.0f, 1.0f) : 0.0f;

            Entry->unk_190->PushState(!unk_404_0, unk_404_0, Alpha);
            return;
        }
    }
}
