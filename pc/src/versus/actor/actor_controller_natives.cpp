// Work item w3 0238: UnrealScript natives (Engine, UnActor.cpp / UnController.cpp).
// RVA 0xf0f80 AActor::execSuggestFallVelocity, 0xf1050 AController::execLineOfSightTo.
// Both objects were built with /GL: the natives keep thiscall (their addresses go
// into GNatives), but their callees use LTCG register conventions:
// SuggestFallVelocity takes the result in ECX, Dest in EDX, Start in EAX;
// LineOfSightTo takes this in EDI. The callee bodies at the end of the file are
// approximate stand-ins (not matched) that give the linker those conventions.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "pawn.h"
#include "controller.h"
#include "info.h"
#include "../script/frame.h"

class __single_inheritance UObject;
class UStruct;

FLOAT appSqrt(FLOAT F);

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class ULevel;

void AActor::execSuggestFallVelocity(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Destination);
    P_GET_VECTOR(Start);
    P_GET_FLOAT(MaxZ);
    P_GET_FLOAT(MaxXYSpeed);
    P_FINISH;
    *(FVector *)Result = SuggestFallVelocity(Destination, Start, MaxXYSpeed, 0.f, MaxZ, MaxXYSpeed);
}

void AController::execLineOfSightTo(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Other);
    P_FINISH;
    *(DWORD *)Result = LineOfSightTo(Other, 0);
}

// Scaffolding for the LTCG link, not part of the unit. Stand-ins for the callees
// (retail 0xb01e0 AActor::SuggestFallVelocity, 0xf14a0 AController::LineOfSightTo),
// compiled with /GL so the call sites get retail's conventions.
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)

FVector AActor::SuggestFallVelocity(const FVector &Dest, const FVector &Start, FLOAT XYSpeed,
                                    FLOAT BaseZ, FLOAT JumpZ, FLOAT MaxXYSpeed)
{
    FLOAT DX = Dest.X - Start.X;
    FLOAT DY = Dest.Y - Start.Y;
    FLOAT DistZ = Dest.Z - Start.Z;
    FLOAT XYDist = (FLOAT)sqrt(DX * DX + DY * DY);
    if (XYDist == 0.f || XYSpeed == 0.f)
        return FVector(0.f, 0.f, BaseZ < JumpZ ? JumpZ : BaseZ);
    FLOAT Scale = XYSpeed / XYDist;
    if (DistZ > MaxXYSpeed)
        Scale = MaxXYSpeed / XYDist;
    else if (DistZ < 0.f)
        DistZ = (FLOAT)sqrt(-DistZ) * JumpZ;
    return FVector(DX * Scale, DY * Scale, DistZ + BaseZ);
}

struct FCheckResult
{
    FCheckResult *Next;
    AActor *Actor;
    BYTE unk_8[0x40];
    FCheckResult(FLOAT InTime, FCheckResult *InNext);
};
class ULevel
{
public:
    void SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                         const FVector &Start, DWORD TraceFlags, DWORD Extra);
};
extern DWORD GTraceExtra;
extern class UClass *PlayerClass;

UBOOL AController::LineOfSightTo(AActor *Other, INT bUseLOSFlag)
{
    if (!Other)
        return 0;
    AActor *ViewTarg = GetViewTarget();
    FVector ViewPoint = ViewTarg->Location;
    if (ViewTarg == Pawn)
        ViewPoint.Z += Pawn->BaseEyeHeight;
    FCheckResult Hit(1.f, 0);
    FLOAT DistSq;
    const FVector &OtherLoc = Other->Location;
    if (Other == Enemy)
    {
        XLevel->SingleLineCheck(Hit, this, OtherLoc, ViewPoint, 0x286, GTraceExtra);
        if (Hit.Actor && Hit.Actor != Other)
        {
            FVector Head(Enemy->Location.X, Enemy->Location.Y, Enemy->Location.Z + Enemy->BaseEyeHeight);
            XLevel->SingleLineCheck(Hit, this, Head, ViewPoint, 0x286, GTraceExtra);
        }
        if (!Hit.Actor || Hit.Actor == Other)
        {
            LastSeenTime = Level->TimeSeconds;
            LastSeeingPos = GetViewTarget()->Location;
            LastSeenPos = Enemy->Location;
            bEnemyInfoValid = 1;
            return 1;
        }
        FVector D = OtherLoc - ViewTarg->Location;
        DistSq = D.SizeSquared();
        if (Other->CollisionRadius * Other->CollisionRadius / DistSq < 0.0001f)
            return 0;
    }
    else
    {
        XLevel->SingleLineCheck(Hit, this, OtherLoc, ViewPoint, 0x286, GTraceExtra);
        if (!Hit.Actor || Hit.Actor == Other)
            return 1;
        FVector D = OtherLoc - ViewTarg->Location;
        DistSq = D.SizeSquared();
        if (DistSq > 64000000.f)
            return 0;
        if ((!bIsPlayer || !Other->IsA(PlayerClass)) && DistSq > 4000000.f)
            return 0;
        if (!bUseLOSFlag || !bLOSflag)
        {
            FVector Head(OtherLoc.X, OtherLoc.Y, OtherLoc.Z + Other->CollisionHeight * 0.8f);
            XLevel->SingleLineCheck(Hit, this, Head, ViewPoint, 0x286, GTraceExtra);
            if (!Hit.Actor || Hit.Actor == Other)
                return 1;
        }
        if (bUseLOSFlag && !bLOSflag)
            return 0;
        if (Other->CollisionRadius * Other->CollisionRadius / DistSq < 0.00015f)
            return 0;
    }
    FVector Points[4];
    FLOAT R = Other->CollisionRadius;
    Points[0] = FVector(OtherLoc.X + R, OtherLoc.Y + R, OtherLoc.Z);
    Points[1] = FVector(OtherLoc.X - R, OtherLoc.Y - R, OtherLoc.Z);
    Points[2] = FVector(OtherLoc.X - R, OtherLoc.Y + R, OtherLoc.Z);
    Points[3] = FVector(OtherLoc.X + R, OtherLoc.Y - R, OtherLoc.Z);
    INT IMin = 0, IMax = 0;
    FLOAT CurrentMin = (Points[0] - ViewPoint).SizeSquared();
    FLOAT CurrentMax = CurrentMin;
    for (INT i = 1; i < 4; i++)
    {
        FLOAT NextSize = (Points[i] - ViewPoint).SizeSquared();
        if (NextSize > CurrentMax)
        {
            CurrentMax = NextSize;
            IMax = i;
        }
        else if (NextSize < CurrentMin)
        {
            CurrentMin = NextSize;
            IMin = i;
        }
    }
    for (INT i = 0; i < 3; i++)
    {
        if (i != IMin && i != IMax)
        {
            XLevel->SingleLineCheck(Hit, this, Points[i], ViewPoint, 0x286, GTraceExtra);
            if (!Hit.Actor || Hit.Actor == Other)
                return 1;
        }
    }
    return 0;
}

typedef void (AActor::*ActorNative)(FFrame &, void *const);
extern ActorNative KeepSuggestFallVelocity;
extern ActorNative KeepLineOfSightTo;
void Driver_f0f80() { KeepSuggestFallVelocity = &AActor::execSuggestFallVelocity; }
void Driver_f1050() { KeepLineOfSightTo = (ActorNative)&AController::execLineOfSightTo; }
