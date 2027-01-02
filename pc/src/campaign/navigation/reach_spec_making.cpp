// reach_spec_making.cpp -- how a way between two navigation points is measured, joined and drawn
//
// The names of the functions are invented. The class is Engine.ReachSpec.
#include "reach_spec_making.h"
#include "../actor/info_points.h"
#include "../actor/pawns.h"
#include "../level/check_result.h"
#include "../level/level.h"
#include "../object/class.h"

// A pawn that falls this fast takes no harm.
#define SAFE_FALL_SPEED 1200

// The flag of an object that other packages may use.
#define RF_Public 0x00000004

// The size of the smallest pawn that uses the ways.
#define SCOUT_RADIUS 36
#define SCOUT_HEIGHT 88

// UReachSpec::operator== -- whether two ways are equal for every pawn
UBOOL UReachSpec::operator==(const UReachSpec &Other)
{
    return Distance == Other.Distance && CollisionRadius == Other.CollisionRadius
           && CollisionHeight == Other.CollisionHeight && MoveFlags == Other.MoveFlags
           && (MaxFallSpeed <= SAFE_FALL_SPEED) == (Other.MaxFallSpeed <= SAFE_FALL_SPEED);
}

// UReachSpec::GetColor -- the colour in which the editor draws the way
FPlane UReachSpec::GetColor()
{
    if (MoveFlags & REACH_Flag100) {
        return FPlane(1.0f, 1.0f, 0.0f, 0.0f);
    }
    if (MoveFlags & REACH_Flag80) {
        return FPlane(1.0f, 0.0f, 0.0f, 0.0f);
    }
    if (MoveFlags & REACH_Flag20) {
        return FPlane(1.0f, 0.0f, 1.0f, 0.0f);
    }
    if (MoveFlags & REACH_Flag40) {
        return FPlane(1.0f, 0.5f, 1.0f, 0.0f);
    }
    if (MoveFlags & REACH_Flag800) {
        return FPlane(0.24f, 0.59f, 0.1f, 0.0f);
    }
    if (MoveFlags & REACH_Flag400) {
        return FPlane(0.85f, 0.68f, 0.68f, 0.0f);
    }
    if (MoveFlags & REACH_Flag10) {
        return FPlane(1.0f, 0.0f, 1.0f, 0.0f);
    }
    if (MoveFlags & REACH_Flag8) {
        return FPlane(1.0f, 0.09f, 0.1f, 0.0f);
    }
    if (CollisionRadius >= 36 && CollisionHeight >= 80 && !(MoveFlags & REACH_Flag2)) {
        return FPlane(0.0f, 1.0f, 0.0f, 0.0f);
    }
    return FPlane(0.0f, 0.0f, 1.0f, 0.0f);
}

// UReachSpec::Combine -- one way in place of this one and the next
UReachSpec *UReachSpec::Combine(const UReachSpec &Next)
{
    UReachSpec *Result = ConstructObject<UReachSpec>(UReachSpec::StaticClass(), GetOuter(), NAME_None, RF_Public);
    Result->CollisionRadius = Min(CollisionRadius, Next.CollisionRadius);
    Result->CollisionHeight = Min(CollisionHeight, Next.CollisionHeight);
    Result->MoveFlags = MoveFlags | Next.MoveFlags;
    Result->Distance = Distance + Next.Distance;
    Result->MaxFallSpeed = Max(MaxFallSpeed, Next.MaxFallSpeed);
    return Result;
}

// UReachSpec::Measure -- lets a pawn of the usual size walk from the start to the end, and keeps what it took
UBOOL UReachSpec::Measure(APawn *Scout)
{
    Scout->SetCollisionSize(SCOUT_RADIUS, SCOUT_HEIGHT, 0);
    UBOOL bPlaced = Scout->GetLevel()->FarMoveActor(Scout, Start->Location);
    if (bPlaced && Scout->Physics == PHYS_Walking) {
        FCheckResult Hit(1.0f);
        Scout->GetLevel()->MoveActor(Scout, FVector(0.0f, 0.0f, Start->CollisionHeight * -1.0f), Scout->Rotation, Hit);
    }
    INT Flags = !bPlaced ? 0 : Scout->pointReachable(End->Location, 0, 0);
    if (!Flags) {
        return 0;
    }
    MoveFlags = Flags;
    CollisionRadius = SCOUT_RADIUS;
    CollisionHeight = SCOUT_HEIGHT;
    FVector Way = End->Location - Start->Location;
    Distance = (INT)appSqrt(Way.X * Way.X + Way.Y * Way.Y + Way.Z * Way.Z);
    return 1;
}

// UReachSpec::PlaceScout -- puts a pawn on the floor at the start of the way
UBOOL UReachSpec::PlaceScout(APawn *Scout)
{
    FCheckResult Hit(1.0f);
    UBOOL bPlaced = 0;
    if (Start->Base) {
        FLOAT Wider = Max(0.0f, Scout->CollisionRadius - Start->CollisionRadius);
        FLOAT Up = Scout->CollisionHeight - Start->CollisionHeight + Wider;
        FVector Lift(0.0f, 0.0f, Up);
        if (Scout->GetLevel()->FarMoveActor(Scout, Start->Location + Lift)) {
            bPlaced = 1;
            Scout->GetLevel()->MoveActor(Scout, Lift * -1.0f, Scout->Rotation, Hit);
        }
    }
    if (!bPlaced && !Scout->GetLevel()->FarMoveActor(Scout, Start->Location)) {
        return 0;
    }
    if (Scout->Physics == PHYS_Walking) {
        Scout->GetLevel()->MoveActor(Scout, FVector(0.0f, 0.0f, Start->CollisionHeight * -1.0f), Scout->Rotation, Hit);
    }
    return 1;
}
