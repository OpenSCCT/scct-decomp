// campaign_leaf_35a460.cpp -- method at VA 0x10c5a460: when flag 2 at 0x588 is set, copies Source to
// Result and moves its pitch toward the pitch at 0x5a0 by the rate at 0x47c times DeltaTime times
// 0.1, stopping on it, then clamps it to the pitches at 0x59c and 0x598; otherwise stores the value
// at 0x4b0 as Result's pitch. The class, member, method and parameter names are invented; FRotator
// and Clamp are the engine's, and the offsets and the constant are the binary's.

#include "unreal_math.h"

class UnkType_10c5a460
{
public:
    void Unk_10c5a460(FLOAT DeltaTime, const FRotator& Source, FRotator& Result);

private:
    char unk_0[0x47c];
    INT unk_47c;
    char unk_480[0x4b0 - 0x480];
    INT unk_4b0;
    char unk_4b4[0x588 - 0x4b4];
    DWORD unk_588_0 : 1;
    DWORD unk_588_1 : 1;
    char unk_58c[0x598 - 0x58c];
    INT unk_598;
    INT unk_59c;
    INT unk_5a0;
};

// UnkType_10c5a460::Unk_10c5a460
void UnkType_10c5a460::Unk_10c5a460(FLOAT DeltaTime, const FRotator& Source, FRotator& Result)
{
    if ( unk_588_1 )
    {
        Result = Source;
        if ( Source.Pitch < unk_5a0 )
        {
            Result.Pitch = (INT)( Result.Pitch + unk_47c * DeltaTime * 0.1f );
            if ( Result.Pitch > unk_5a0 )
            {
                Result.Pitch = unk_5a0;
            }
        }
        else if ( Source.Pitch > unk_5a0 )
        {
            Result.Pitch = (INT)( Result.Pitch - unk_47c * DeltaTime * 0.1f );
            if ( Result.Pitch < unk_5a0 )
            {
                Result.Pitch = unk_5a0;
            }
        }
        Result.Pitch = Clamp(Result.Pitch, unk_59c, unk_598);
    }
    else
    {
        Result.Pitch = unk_4b0;
    }
}
