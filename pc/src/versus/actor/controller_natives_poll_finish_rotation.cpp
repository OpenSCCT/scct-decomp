// Work item 0239: Versus RVA 0xf1110-0xf1491.
// Retail compiled this unit with VC7.0 /GL and linked it with /LTCG.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "pawn.h"
#include "../game/player/splayer_controller.h"
#include "../script/frame.h"


template<class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }

struct FFrame;
class UFunction;

// Inlined into the poll below by the link-time optimiser.
UBOOL APawn::ReachedDesiredRotation()
{
    INT YawDiff = DesiredRotation.Yaw - (Rotation.Yaw & 65535);
    UBOOL bResult = Abs(YawDiff) < 2000;
    if (!bResult)
        bResult = Abs(YawDiff) > 63535;
    return bResult;
}

// RVA 0xf1110: latent poll for FinishRotation.
void AController::execPollFinishRotation(FFrame &Stack, void *Result)
{
    if (!Pawn || Pawn->ReachedDesiredRotation())
        StateFrame->LatentAction = 0;
}

// RVA 0xf13f0: ASPlayerController vtable slot 79.
AActor *APlayerController::GetViewTarget()
{
    if (RealViewTarget) {
        AActor *OldTarget = ViewTarget;
        AActor *P = RealViewTarget->Pawn;
        if (P) {
            if (!P->bDeleteMe)
                ViewTarget = P;
            else
                ViewTarget = RealViewTarget;
        } else if (!OldTarget) {
            ViewTarget = RealViewTarget;
        }
        if (OldTarget != ViewTarget) {
            if (IsLocalPlayerController())
                return ViewTarget;
            eventClientSetViewTarget(ViewTarget);
            return ViewTarget;
        }
    } else if (!ViewTarget) {
        if (Pawn && !Pawn->bDeleteMe && !Pawn->bPendingDelete) {
            ViewTarget = Pawn;
            return Pawn;
        }
        ViewTarget = this;
    }
    return ViewTarget;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
struct TargetChanged_Parms { AActor *NewTarget; };
// Script event at RVA 0xf21a0 (work item 0242); kept out of line as in retail.
__declspec(noinline) void APlayerController::eventClientSetViewTarget(AActor *NewTarget)
{
    TargetChanged_Parms Parms;
    Parms.NewTarget = NewTarget;
    ProcessEvent(FindFunctionChecked(FName(NAME_ClientSetViewTarget)), &Parms);
}
typedef void (AController::*ControllerNative)(FFrame &, void *);
void Driver_f1110() { ControllerNative N = &AController::execPollFinishRotation; Escape(&N); }
typedef AActor *(ASPlayerController::*ResolveFn)();
#pragma inline_depth(0)
void Keep_GetViewTarget(APlayerController *Object)
{
    Object->APlayerController::GetViewTarget();
}
#pragma inline_depth()

void Driver_f13f0() { Escape((void *)&Keep_GetViewTarget); ResolveFn F = &APlayerController::GetViewTarget; Escape(&F); }
