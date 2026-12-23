// versus_volume_decorations_link.cpp -- callees of the decoration code, as link context
//
// Copies of recorded functions. The link derives the registers a function takes its arguments
// in from its body.
#define VERSUS_BOX_EXTENT_CALLED   // retail calls the copy out of line
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_volume_decorations.h"
#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

// 0x9e0f0
__declspec(noinline) FVector FBox::GetExtent() const
{
    return (Max - Min) * 0.5f;
}

// 0x500c0
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)((FLOAT)atan2(Y, X) * (FLOAT)MAXWORD / (2.f * 3.1415926535897932f));
    R.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * (FLOAT)MAXWORD
                    / (2.f * 3.1415926535897932f));
    R.Roll = 0;
    return R;
}

// 0x4ff40
__declspec(noinline) FVector FMatrix::TransformFVector(const FVector &V) const
{
    return TransformFPlane(FPlane(V, 1.f));
}

// 0x90370
__declspec(noinline) void AActor::SetDrawScale(FLOAT NewScale)
{
    if ((unk_2f0 & 0x1000) && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    DrawScale = NewScale;
    if ((unk_2f0 & 0x1000) && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    unk_2ec |= 4;
}

__declspec(dllimport) extern const FVector GDownVector;

enum { WORLD_MAX = 524288 };
enum { DT_StaticMesh = 8 };
enum { TRACE_World = 0x86 };

class UMaterial;

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

// 0xf74a0: moves an actor to the ground below it
__declspec(noinline) UBOOL ULevel::DropToFloor(AActor *Actor, INT bAlign, AActor *Volume)
{
    FVector Direction = GDownVector;
    FVector Extent(Actor->CollisionRadius, Actor->CollisionRadius, Actor->CollisionHeight);
    if (Extent.IsZero() && Actor->DrawType == DT_StaticMesh) {
        UStaticMesh *Mesh = Actor->StaticMesh;
        if (Mesh) {
            FVector BoxExtent = Mesh->GetRenderBoundingBox(0).GetExtent();
            FLOAT Radius = Mesh->GetRenderBoundingSphere(0).W;
            Extent = FVector(Radius, Radius, BoxExtent.Z);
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
