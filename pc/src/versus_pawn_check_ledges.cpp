// versus_pawn_check_ledges.cpp -- keeps a walking pawn from stepping off a ledge
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_walking_layout.h"

// The distances and trace flags of the check. Names invented.
#define LEDGE_DEPTH         38.0f
#define SLIDE_DISTANCE      34.0f
#define FLOOR_MARGIN        4.0f
#define MIN_FLOOR_NORMAL_Z  0.7f
#define FLOOR_TRACE         0xdf
#define LEDGE_TRACE         0x2df

inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

// ASBasePawn::CheckForLedges: returns the move the pawn may make. That is Delta when a wall or a
// floor lies ahead, a move of the same length to one side when only that side has a floor, and
// zero when neither side has one.
FVector ASBasePawn::CheckForLedges(FVector AccelDir, FVector Delta, FVector GravDir,
                                   INT &bCheckedFall, AActor *&OldBase)
{
    FCheckResult Hit(1.f);
    FVector Extent(CollisionRadius, CollisionRadius, CollisionHeight);
    Extent.X *= 0.25;
    Extent.Y *= 0.25;

    // A wall ahead keeps the pawn on its floor.
    FVector Ahead = bAvoidLedges ? AccelDir * 0.75f * CollisionRadius : AccelDir * CollisionRadius;
    FVector Dest = Location + Delta + Ahead;
    GetLevel()->SingleLineCheck(Hit, this, Dest, Location, LEDGE_TRACE, GMath_Zero);
    if (Hit.Time != 1.f)
        return Delta;

    // Look for a floor below, no deeper than a slope of its angle would reach.
    FLOAT DeltaSize = Delta.Size();
    FLOAT CheckDist = Max(SLIDE_DISTANCE, DeltaSize + CollisionRadius) + CollisionHeight
        + FLOOR_MARGIN;
    GetLevel()->SingleLineCheck(Hit, this, Dest + GravDir * CheckDist, Dest, FLOOR_TRACE,
                                GMath_Zero);
    if (!bAvoidLedges)
        Dest = Location + Delta;
    if (Hit.Time == 1.f || Hit.Normal.Z < MIN_FLOOR_NORMAL_Z
        || CheckDist * Hit.Time > Min(SLIDE_DISTANCE, appSqrt(1.f - Hit.Normal.Z * Hit.Normal.Z)
            * ((DeltaSize + CollisionRadius) / Hit.Normal.Z)) + CollisionHeight + FLOOR_MARGIN) {
        GetLevel()->SingleLineCheck(Hit, this, Dest, Location, LEDGE_TRACE, Extent);
        if (Hit.Time != 1.f)
            return Delta;
        GetLevel()->SingleLineCheck(Hit, this, Dest + GravDir * LEDGE_DEPTH, Dest, LEDGE_TRACE,
                                    Extent);
    }

    if (Hit.Time == 1.f || Hit.Normal.Z < MIN_FLOOR_NORMAL_Z) {
        // No floor ahead: try to go along the ledge, to one side and then to the other.
        FVector Dir = Dest - Location;
        Dir = Dir.SafeNormal();
        FVector Side(Dir.Y, Dir.X * -1.f, 0.f);
        FVector SideDest = Dest + Side * DeltaSize;
        GetLevel()->SingleLineCheck(Hit, this, SideDest, Dest, LEDGE_TRACE, Extent);
        if (Hit.Time == 1.f) {
            GetLevel()->SingleLineCheck(Hit, this, SideDest + GravDir * LEDGE_DEPTH, SideDest,
                                        LEDGE_TRACE, Extent);
            if (Hit.Time < 1.f && Hit.Normal.Z >= MIN_FLOOR_NORMAL_Z) {
                FVector NewDir = (SideDest - Location).SafeNormal();
                return NewDir * DeltaSize;
            }
        }
        FVector OtherDest = Dest - Side * DeltaSize;
        GetLevel()->SingleLineCheck(Hit, this, OtherDest, Dest, LEDGE_TRACE, Extent);
        if (Hit.Time == 1.f) {
            GetLevel()->SingleLineCheck(Hit, this, OtherDest + GravDir * LEDGE_DEPTH, OtherDest,
                                        LEDGE_TRACE, Extent);
            if (Hit.Time < 1.f && Hit.Normal.Z >= MIN_FLOOR_NORMAL_Z) {
                FVector NewDir = (OtherDest - Location).SafeNormal();
                return NewDir * DeltaSize;
            }
        }
        return GMath_Zero;
    }
    return Delta;
}

void Escape(void *);

// Scaffolding for the link, not part of the unit.
void Driver_CheckForLedges(ASBasePawn *A, ASBasePawn *B, FVector *V, INT &bCheckedFall)
{
    FVector N = A->CheckForLedges(V[1], V[2], V[3], bCheckedFall, A->Base);
    FVector M = B->CheckForLedges(V[4], V[2], V[3], bCheckedFall, B->Base);
    Escape(&N);
    Escape(&M);
}
