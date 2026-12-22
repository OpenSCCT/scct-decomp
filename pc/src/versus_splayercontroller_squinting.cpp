// versus_splayercontroller_squinting.cpp -- how far a defender narrows his eyes
#include "versus_splayer_moves.h"

extern "C" int __cdecl abs(int Value);

// SBase.SGadTorche: the lamp on a defender's weapon
class ASGadTorche : public ASGadget {
public:
    FLOAT    WantedNormalInfluence;
    BITFIELD bInUse : 1;
};

// SBase.SPAWNDEFENSE, up to the lamp
class ASPAWNDEFENSE : public ASBasePawn {
public:
    BITFIELD              bDebug : 1;
    class ASWeaponDefenseDummy *WeaponDummy;
    BITFIELD              bLaserOn : 1;
    FLOAT                 CrouchingBob;
    FLOAT                 WalkingBob;
    ASGadTorche          *Torche;
};

// SBase.SPlayerController.NativeComputeSquinting: the eyes narrow while the player stands still
// without his lamp. They open again when he moves or lights it.
void ASPlayerController::execNativeComputeSquinting(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;

    if (bBinocularVision || !((ASPAWNDEFENSE *)Pawn)->Torche) {
        SquintingFactor = 0.0f;
        return;
    }

    if (((ASPAWNDEFENSE *)Pawn)->Torche->bInUse) {
        DurationStatic = 0.0f;
        DurationForSquinting -= DeltaTime;
    } else {
        FLOAT Speed = Pawn->Velocity.Size();
        if (Speed < 5.0f && abs((INT)aLookUp) <= 10 && abs((INT)aTurn) <= 10) {
            DurationStatic += DeltaTime;
            if (DurationStatic > 0.5)
                DurationForSquinting += DeltaTime;
        } else {
            DurationStatic = 0.0f;
            if (Speed < 80.0f) {
                DurationForSquinting -= DeltaTime * 0.3f;
                if (DurationForSquinting < 1.2f)
                    DurationForSquinting = 1.2f;
            } else {
                DurationForSquinting -= DeltaTime;
            }
        }
    }

    if (DurationForSquinting < 0.0f)
        DurationForSquinting = 0.0f;
    else if (DurationForSquinting > 2.0f)
        DurationForSquinting = 2.0f;

    if (DurationForSquinting < 1.0f)
        SquintingFactor = DurationForSquinting * 0.15;
    else
        SquintingFactor = (DurationForSquinting - 1.0f) * 0.25 + 0.15;
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_Squinting()
{
    EscapeNative(&ASPlayerController::execNativeComputeSquinting);
}
