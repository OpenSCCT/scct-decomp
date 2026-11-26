// campaign_leaf_35a370.cpp -- method at VA 0x10c5a370: counts the timer at 0x584 down by DeltaTime;
// when it runs out, toggles flag 2 at 0x588 and restarts it at 1 plus twice the free function at
// VA 0x10ccac40, and, when the value at 0x5a4 is negative and the flag is now set, moves the value
// at 0x5a0 away from the middle of 0x59c..0x598 by half that range plus a random part of it from
// the free function at VA 0x10ccac00, clamped to the range. Its second argument is not read. The
// class, member, method, parameter and local names are invented; Clamp is the engine's, and the
// offsets, the constants and the addresses are the binary's.

#include "unreal_math.h"

FLOAT Unk_10ccac40();
INT Unk_10ccac00();

class UnkType_10c5a370
{
public:
    void Unk_10c5a370(FLOAT DeltaTime, INT Unused);

private:
    char unk_0[0x584];
    FLOAT unk_584;
    DWORD unk_588_0 : 1;
    DWORD unk_588_1 : 1;
    char unk_58c[0x598 - 0x58c];
    INT unk_598;
    INT unk_59c;
    INT unk_5a0;
    INT unk_5a4;
};

// UnkType_10c5a370::Unk_10c5a370
void UnkType_10c5a370::Unk_10c5a370(FLOAT DeltaTime, INT Unused)
{
    unk_584 -= DeltaTime;
    if ( unk_584 <= 0.0f )
    {
        unk_588_1 = !unk_588_1;
        unk_584 = Unk_10ccac40() * 2.0f + 1.0f;
        if ( unk_5a4 < 0 && unk_588_1 )
        {
            INT HalfRange = ( unk_598 - unk_59c ) / 2;
            INT Step = Unk_10ccac00() % HalfRange + HalfRange;

            unk_5a0 = Clamp(unk_5a0 > ( unk_59c + unk_598 ) * 0.5f ? unk_5a0 - Step : unk_5a0 + Step,
                unk_59c, unk_598);
        }
    }
}
