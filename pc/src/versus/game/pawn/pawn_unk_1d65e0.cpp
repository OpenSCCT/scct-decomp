// pawn_unk_1d65e0.cpp -- the pawn's pending move and turn at RVA 0x1d65e0

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../math/core_math.h"
#include "spawns.h"

struct FCheckResult {
    BYTE unk_0[0x38];

    FCheckResult(FLOAT InTime = 1.0f, FCheckResult *InNext = 0);
};

class ULevel {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bExtra = 0);
    UBOOL FarMoveActor(AActor *Actor, const FVector &DestLocation, UBOOL bTest = 0,
                       UBOOL bNoCheck = 0, UBOOL bAttachedMove = 0);
};

// ASBasePawn::sub_1d65e0
void ASBasePawn::EndRootMotion()
{
    if (Role < 3) {
        return;
    }
    if (vSpeedAfterRM != FVector(0.0f, 0.0f, 0.0f)) {
        Velocity = vSpeedAfterRM;
        vSpeedAfterRM = GMath_Zero;
    }
    if (vMoveAfterRM != FVector(0.0f, 0.0f, 0.0f) || rRotAfterRM != 0) {
        if (!bReverseRM) {
            FCheckResult Hit(1.0f);
            XLevel->MoveActor(this, GMath_Zero, FRotator(0, rRotAfterRM + rRotBeforeRM, 0), Hit);
            if (!vMoveAfterRM.IsZero()) {
                XLevel->FarMoveActor(this, vLocationBeforeRM + vMoveAfterRM, 0, 1, 1);
            }
        } else {
            FCheckResult Hit(1.0f);
            XLevel->MoveActor(this, GMath_Zero, FRotator(0, rRotBeforeRM, 0), Hit);
            XLevel->FarMoveActor(this, vLocationBeforeRM, 0, 1, 1);
        }
        bReverseRM = 0;
    }
}
