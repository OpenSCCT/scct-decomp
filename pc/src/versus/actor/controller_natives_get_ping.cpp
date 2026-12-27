// Work item w3 0234 (RVA 0xf0080-0xf0619): AController natives (UnController.cpp, Engine).
//   0xf0080 AController::execGetPing
//   0xf00e0 AController::execCanSee
//   0xf0130 AController::execPickTarget
// Engine was built with /GL and linked with /LTCG: AController::LineOfSightTo
// (0xf1170) takes `this` in EAX, Other in ESI and bUseLOSFlag in EBX.
// Field names follow UE2 (UT2003/2004) AController/APawn/ALevelInfo where the
// offsets agree with their use here; names marked "uncertain" are guesses.
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "game_info.h"
#include "replication_info.h"
#include "pawn.h"
#include "controller.h"
#include "../net/net_connection.h"
#include "../script/frame.h"
#include "../object/uclass.h"


class UProperty;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

#define P_GET_FLOAT(var) FLOAT var = 0.f; Stack.Step(Stack.Object, &var);
#define P_GET_VECTOR(var) FVector var; Stack.Step(Stack.Object, &var);
#define P_GET_ACTOR(var) AActor *var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT_REF(var) FLOAT var##T = 0.f; Stack.StepRef(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FLOAT *var = GPropAddr ? (FLOAT *)GPropAddr : &var##T;
#define P_FINISH Stack.Code++;

#define TRACE_PickTarget 0x286

// SCCT's FCheckResult (0x38 bytes): only Actor is initialised by the constructor.
struct FCheckResult {
    FCheckResult *Next;         // +0x00
    AActor *Actor;              // +0x04
    BYTE unk_8[0x38 - 0x08];
    FCheckResult() : Actor(0) {}
};

// Last argument of SingleLineCheck: a dword global (VA 0x10ccacc0), meaning unknown.
extern DWORD GSingleLineCheckArg_10ccacc0;

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    AActor **Actors;            // +0x2c (TArray<AActor*> data)
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, DWORD Extra); // RVA 0x11d200
};

class ATeamInfo;

void AController::execGetPing(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (((APlayerController *)this)->Player && ((UObject *)((APlayerController *)this)->Player)->IsA(UNetConnection::StaticClass())) {
        INT Ping = (INT)(((UNetConnection *)((APlayerController *)this)->Player)->BestLag * 1000.f);
        *(INT *)Result = Ping > 5 ? Ping : 5;
    } else {
        *(INT *)Result = 0;
    }
}

void AController::execCanSee(FFrame &Stack, RESULT_DECL)
{
    P_GET_ACTOR(Other);
    P_FINISH;
    *(DWORD *)Result = LineOfSightTo(Other, 0);
}

void AController::execPickTarget(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(bestAim);
    P_GET_FLOAT_REF(bestDist);
    P_GET_VECTOR(FireDir);
    P_GET_VECTOR(projStart);
    P_GET_FLOAT(MaxRange);
    P_FINISH;

    APawn *pick = 0;
    FLOAT VerticalAim = *bestAim * 3.f - 2.f;
    FCheckResult Hit;
    MaxRange *= MaxRange;
    FVector ViewPoint = Pawn->Location;
    ViewPoint.Z += Pawn->EyeHeight;

    for (AController *next = ((ALevelInfo *)XLevel->Actors[0])->ControllerList; next; next = next->nextController) {
        if (next == this || !next->Pawn || next->Pawn->Health <= 0 || !next->Pawn->bProjTarget)
            continue;
        if (PlayerReplicationInfo && next->PlayerReplicationInfo && Level->Game->bTeamGame
            && PlayerReplicationInfo->Team == next->PlayerReplicationInfo->Team)
            continue;
        const FVector &TargetLoc = next->Pawn->Location;
        FVector AimDir = TargetLoc - projStart;
        FLOAT aim = AimDir | FireDir;
        if (aim > 0.f) {
            FVector FireDir2D(FireDir.X, FireDir.Y, 0.f);
            FireDir2D.Normalize();
            FLOAT aim2D = FireDir2D | AimDir;
            FLOAT FireDist = AimDir.SizeSquared();
            if (FireDist < MaxRange || (bIsAPlayerController && FovAngle != ((APlayerController *)this)->DesiredFOV)) {
                FireDist = appSqrt(FireDist);
                FLOAT Scale = 1.f / FireDist;
                aim *= Scale;
                if (aim > *bestAim) {
                    XLevel->SingleLineCheck(Hit, this, TargetLoc, ViewPoint, TRACE_PickTarget, GSingleLineCheckArg_10ccacc0);
                    if (Hit.Actor)
                        XLevel->SingleLineCheck(Hit, this, FVector(next->Pawn->Location.X, next->Pawn->Location.Y, next->Pawn->Location.Z + next->Pawn->EyeHeight), ViewPoint, TRACE_PickTarget, GSingleLineCheckArg_10ccacc0);
                    if (!Hit.Actor) {
                        pick = next->Pawn;
                        *bestAim = aim;
                        *bestDist = FireDist;
                    }
                } else if (!pick && aim2D * Scale > *bestAim && aim > VerticalAim) {
                    XLevel->SingleLineCheck(Hit, this, TargetLoc, ViewPoint, TRACE_PickTarget, GSingleLineCheckArg_10ccacc0);
                    if (Hit.Actor)
                        XLevel->SingleLineCheck(Hit, this, FVector(next->Pawn->Location.X, next->Pawn->Location.Y, next->Pawn->Location.Z + next->Pawn->EyeHeight), ViewPoint, TRACE_PickTarget, GSingleLineCheckArg_10ccacc0);
                    if (!Hit.Actor) {
                        pick = next->Pawn;
                        *bestDist = FireDist;
                    }
                }
            }
        }
    }
    *(APawn **)Result = pick;
}

// Scaffolding for the LTCG link, not part of the unit. LineOfSightTo is
// defined only so the linker gives it the register convention retail uses.
void LosHelper(AActor *A, INT B);
__declspec(noinline) UBOOL AController::LineOfSightTo(AActor *Other, INT bUseLOSFlag)
{
    APawn *P = Pawn;
    if (!P || !Other)
        return 0;
    LosHelper(Other, 1);
    LosHelper(Other, 2);
    LosHelper(Other, 3);
    LosHelper(P, bUseLOSFlag);
    LosHelper(Other, 4);
    return bUseLOSFlag;
}
void Escape(void *);
typedef void (AController::*ExecFunc)(FFrame &, RESULT_DECL);
void Driver_f0080()
{
    ExecFunc F = &AController::execGetPing;
    Escape(&F);
    F = &AController::execCanSee;
    Escape(&F);
    F = &AController::execPickTarget;
    Escape(&F);
    Escape(&GPropAddr);
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(&GSingleLineCheckArg_10ccacc0);
}
