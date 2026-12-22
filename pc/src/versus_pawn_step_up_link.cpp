// versus_pawn_step_up_link.cpp -- callee of APawn::stepUp, linked in as context (Versus)
//
// AActor::TwoWallAdjust has the body of the recorded unit at 0xb0630.
#include "versus_pawn_step_up.h"

// AActor::TwoWallAdjust (0xb0630)
__declspec(noinline) void AActor::TwoWallAdjust(const FVector &DesiredDir, FVector &Delta,
                                                const FVector &HitNormal,
                                                const FVector &OldHitNormal, FLOAT HitTime)
{
    if ((OldHitNormal | HitNormal) <= 0.f) {
        FVector Dir = HitNormal ^ OldHitNormal;
        Dir = Dir.SafeNormal();
        Delta = Dir * ((Dir | Delta) * (1.f - HitTime));
        if ((Delta | DesiredDir) < 0.f)
            Delta = Delta * -1.f;
    } else {
        Delta = (Delta - HitNormal * (HitNormal | Delta)) * (1.f - HitTime);
        if ((Delta | DesiredDir) <= 0.f)
            Delta = GMath_Zero;
    }
}
