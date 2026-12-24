// random_natives.cpp -- by content; UObject::execRand.

#include "script_frame_partial.h"
#include "../../unreal_math.h"

INT Unk_10ccac00();

// UObject::execRand
void UObject::execRand(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_FINISH;
    INT Random = Unk_10ccac00();
    *(INT *)Result = A > 0 ? Random % A : 0;
}

FLOAT Unk_10ccac40();

// UObject::execFRand
void UObject::execFRand(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FLOAT *)Result = Unk_10ccac40();
}

FLOAT Unk_10ccac70();

// UObject::execLocalFRand
void UObject::execLocalFRand(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FLOAT *)Result = Unk_10ccac70();
}

FVector Unk_10a8a5b0();

// UObject::execVRand
void UObject::execVRand(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FVector *)Result = Unk_10a8a5b0();
}

// UObject::execRotRand: a random rotator, rolled only when bRoll is set
void UObject::execRotRand(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bRoll);
    P_FINISH;
    FRotator RRot;
    RRot.Yaw = (2 * Unk_10ccac00()) % 65535;
    RRot.Pitch = (2 * Unk_10ccac00()) % 65535;
    INT Random = Unk_10ccac00();
    if (bRoll)
        RRot.Roll = (2 * Random) % 65535;
    else
        RRot.Roll = 0;
    *(FRotator *)Result = RRot;
}
