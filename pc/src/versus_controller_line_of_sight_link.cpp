// versus_controller_line_of_sight_link.cpp -- AController::LineOfSightTo, linked in as context
//
// Close to retail's function at RVA 0xf14a0 but not equal to it. It gives callers retail's
// register convention, the controller in edi and both arguments on the stack. Never a unit.
#define CONTROLLER_MEMBERS UBOOL LineOfSightTo(AActor *Other, INT bUseLOSFlag);
#include "versus_controller_layout.h"

#define TRACE_Sight 0x286

// AController::LineOfSightTo: whether nothing stands between the actor this controller looks from
// and Other. It tries the middle of Other, its eyes or its top, and then two of the four points
// at its sides. bUseLOSFlag lets bLOSflag share the work between two calls.
UBOOL AController::LineOfSightTo(AActor *Other, INT bUseLOSFlag)
{
    if (!Other)
        return 0;

    AActor *ViewTarget = GetViewTarget();
    FVector ViewPoint = ViewTarget->Location;
    if (ViewTarget == Pawn)
        ViewPoint.Z += Pawn->BaseEyeHeight;

    FCheckResult Hit(1.f);
    if (Other == Enemy) {
        XLevel->SingleLineCheck(Hit, this, Other->Location, ViewPoint, TRACE_Sight, GMath_Zero);
        if (Hit.Actor && Hit.Actor != Other)
            XLevel->SingleLineCheck(Hit, this,
                                    Enemy->Location + FVector(0.f, 0.f, Enemy->BaseEyeHeight),
                                    ViewPoint, TRACE_Sight, GMath_Zero);
        if (!Hit.Actor || Hit.Actor == Other) {
            LastSeenTime = Level->TimeSeconds;
            LastSeeingPos = GetViewTarget()->Location;
            LastSeenPos = Enemy->Location;
            bEnemyInfoValid = 1;
            return 1;
        }
        if (Other->CollisionRadius * Other->CollisionRadius
                / (Other->Location - ViewTarget->Location).SizeSquared() < 0.0001f)
            return 0;
    } else {
        XLevel->SingleLineCheck(Hit, this, Other->Location, ViewPoint, TRACE_Sight, GMath_Zero);
        if (!Hit.Actor || Hit.Actor == Other)
            return 1;
        FLOAT DistSq = (Other->Location - ViewTarget->Location).SizeSquared();
        if (DistSq > 64000000.f)
            return 0;
        if ((!bIsPlayer || !Other->IsA(APawn::StaticClass())) && DistSq > 4000000.f)
            return 0;
        if (!bUseLOSFlag || !bLOSflag) {
            FVector Top = Other->Location;
            Top.Z += Other->CollisionHeight * 0.8f;
            XLevel->SingleLineCheck(Hit, this, Top, ViewPoint, TRACE_Sight, GMath_Zero);
            if (!Hit.Actor || Hit.Actor == Other)
                return 1;
        }
        if (bUseLOSFlag && !bLOSflag)
            return 0;
        if (Other->CollisionRadius * Other->CollisionRadius / DistSq < 0.00015f)
            return 0;
    }

    FVector Points[4];
    FVector Side(Other->CollisionRadius, Other->CollisionRadius, 0.f);
    Points[1] = Other->Location + Side;
    Points[2] = Other->Location - Side;
    Side.Y = -Side.Y;
    Points[0] = Other->Location - Side;
    Points[3] = Other->Location + Side;
    INT iMin = 0;
    INT iMax = 0;
    FLOAT MinSize = Points[0].SizeSquared();
    FLOAT MaxSize = MinSize;
    FLOAT NextSize = Points[1].SizeSquared();
    if (NextSize > MaxSize) {
        MaxSize = NextSize;
        iMax = 1;
    } else if (NextSize < MinSize) {
        MinSize = NextSize;
        iMin = 1;
    }
    NextSize = Points[2].SizeSquared();
    if (NextSize > MaxSize) {
        MaxSize = NextSize;
        iMax = 2;
    } else if (NextSize < MinSize) {
        MinSize = NextSize;
        iMin = 2;
    }
    NextSize = Points[3].SizeSquared();
    if (NextSize > MaxSize)
        iMax = 3;
    else if (NextSize < MinSize)
        iMin = 3;

    for (INT i = 0; i < 3; i++) {
        if (i != iMin && i != iMax) {
            XLevel->SingleLineCheck(Hit, this, Points[i], ViewPoint, TRACE_Sight, GMath_Zero);
            if (!Hit.Actor || Hit.Actor == Other)
                return 1;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_LineOfSight(AController *A, AActor *B, UBOOL *Out)
{
    Out[0] = A->LineOfSightTo(B, 0);
    Out[1] = ((AController *)B)->LineOfSightTo(A, 1);
}
