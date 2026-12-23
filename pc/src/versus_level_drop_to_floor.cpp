// versus_level_drop_to_floor.cpp -- drops an actor to the ground below it
#define VERSUS_BOX_EXTENT_CALLED   // retail calls the copy out of line
#include "versus_level_drop_to_floor.h"
#include "versus_core_math.h"

__declspec(dllimport) extern const FVector GDownVector;

enum { WORLD_MAX = 524288 };
enum { DT_StaticMesh = 8 };
enum { TRACE_World = 0x86 };

inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

// ULevel::DropToFloor
// Moves the actor to what is below it and, when bAlign is set, turns it to the slope there.
// Returns 0 when there is no ground or the actor does not fit.
UBOOL ULevel::DropToFloor(AActor *Actor, INT bAlign, AActor *Volume)
{
    check(Actor);

    FVector Direction = GDownVector;
    FVector Extent(Actor->CollisionRadius, Actor->CollisionRadius, Actor->CollisionHeight);
    if (Extent.IsZero() && Actor->DrawType == DT_StaticMesh) {
        UStaticMesh *Mesh = Actor->StaticMesh;
        if (Mesh) {
            FLOAT Height = Mesh->GetRenderBoundingBox(0).GetExtent().Z;
            FLOAT Radius = Mesh->GetRenderBoundingSphere(0).W;
            Extent = FVector(Radius, Radius, Height);
        }
    }

    FCheckResult Hit(1.f);
    FVector End = Actor->Location + Direction * WORLD_MAX;
    if (!SingleLineCheck(Hit, Actor, End, Actor->Location, TRACE_World, Extent)) {
        if (Hit.Actor == GetLevelInfo()) {
            FCheckResult PointHit(1.f);
            if (!Hit.Actor->XLevel->Model->PointCheck(PointHit, 0, Hit.Location, Extent, 0))
                return 0;
        }
        FarMoveActor(Actor, Hit.Location, 0, 0, 0);
        if (bAlign) {
            Actor->Rotation = Hit.Normal.Rotation();
            Actor->Rotation.Pitch -= 16384;
        }
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_f74a0(ULevel *Level, AActor *Actor, INT bAlign, AActor *Volume)
{
    if (!Level->DropToFloor(Actor, bAlign, Volume))
        Level->DestroyActor(Actor, 0);
}
