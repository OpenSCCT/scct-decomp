// level_drop_to_floor.cpp -- drops an actor to the ground below it

#include "level_drop_to_floor.h"
#include "../math/core_math.h"
#include "../math/down_vector.h"
#include "../actor/draw_type.h"

enum { WORLD_MAX = 524288 };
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

// The link reads the functions below as context. Other sources record them.

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

// FVector::Rotation
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)((FLOAT)atan2(Y, X) * (FLOAT)MAXWORD / (2.f * 3.1415926535897932f));
    R.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * (FLOAT)MAXWORD
                    / (2.f * 3.1415926535897932f));
    R.Roll = 0;
    return R;
}
