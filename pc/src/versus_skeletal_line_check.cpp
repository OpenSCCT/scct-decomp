// versus_skeletal_line_check.cpp -- a line against a skeletal mesh's collision primitives
#include "versus_skeletal_pose_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

FLOAT SegmentSegmentDist(const FVector &P0, const FVector &P1, const FVector &Q0,
                         const FVector &Q1);                // 0x524f0
UBOOL SegmentHitsCylinder_53930(const FVector &Start, const FVector &End, const FVector &CylEnd,
                                const FVector &CylStart, FLOAT Radius, FLOAT &Time);
void ClosestPointOnSegment(FVector &OutClosest, const FVector &Point, const FVector &Start,
                           const FVector &End);             // 0x52b10
FLOAT PointSegmentDist(const FVector &Point, const FVector &Start, const FVector &End); // 0x52270
UBOOL LineSphereIntersection(const FVector &Origin, const FVector &Center,
                             const FVector &Direction, FLOAT Radius, FLOAT &OutTime); // 0x52d00

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UPrimitive *Primitive;
    FLOAT Time;
    INT Item;
    UObject *Material;
    INT HitBone;
};

// A capsule between two collision points.
struct FCollisionCapsule {
    INT StartPoint;
    INT EndPoint;
    INT Bone;
    INT Priority;
    FLOAT Radius;
};

// A sphere around one collision point.
struct FCollisionSphere {
    INT Point;
    INT Bone;
    INT Priority;
    FLOAT Radius;
};

enum { TRACE_CollisionPrimitives = 0x40000 };

// A hit time past the end of the line: nothing was hit.
#define NO_HIT_TIME 1.001f

// USkeletalMesh::LineCheck. The hit of the highest priority wins, then the earliest one.
UBOOL USkeletalMesh::LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                               const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                               DWORD TraceFlags)
{
    if ((TraceFlags & TRACE_CollisionPrimitives)
        && (CollisionCapsules.Num() > 0 || CollisionSpheres.Num() > 0)) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshGetInstance(Owner);
        UpdateCollisionPoints(this, Instance);
        INT HitBone = 0;
        INT HitPriority = 0;
        FLOAT HitTime = NO_HIT_TIME;
        FVector HitNormal(0.f, 0.f, 0.f);
        FVector HitLocation(0.f, 0.f, 0.f);
        FVector Delta = End - Start;
        FLOAT LengthSquared = Delta.SizeSquared();
        if (LengthSquared == 0.f)
            return 1;
        for (INT i = 0; i < CollisionCapsules.Num(); i++) {
            FCollisionCapsule &Capsule = CollisionCapsules(i);
            FVector &CapsuleStart = Instance->CollisionPoints(Capsule.StartPoint);
            FVector &CapsuleEnd = Instance->CollisionPoints(Capsule.EndPoint);
            FLOAT Time;
            if (SegmentSegmentDist(Start, End, CapsuleStart, CapsuleEnd) < Capsule.Radius
                && SegmentHitsCylinder_53930(Start, End, CapsuleEnd, CapsuleStart, Capsule.Radius,
                                             Time)
                && (HitPriority < Capsule.Priority
                    || (HitPriority == Capsule.Priority && Time < HitTime))) {
                HitTime = Time;
                HitPriority = Capsule.Priority;
                HitLocation = Start + Delta * Time;
                FVector Closest;
                ClosestPointOnSegment(Closest, HitLocation, CapsuleStart, CapsuleEnd);
                HitNormal = (HitLocation - Closest).SafeNormal();
                HitBone = Capsule.Bone;
            }
        }
        for (INT j = 0; j < CollisionSpheres.Num(); j++) {
            FCollisionSphere &Sphere = CollisionSpheres(j);
            FVector &Center = Instance->CollisionPoints(Sphere.Point);
            FLOAT Time;
            if (PointSegmentDist(Center, Start, End) < Sphere.Radius
                && LineSphereIntersection(Start, Center, Delta, Sphere.Radius, Time)) {
                Time = Time / appSqrt(LengthSquared);
                if (HitPriority < Sphere.Priority
                    || (HitPriority == Sphere.Priority && Time < HitTime)) {
                    HitTime = Time;
                    HitPriority = Sphere.Priority;
                    HitLocation = Start + Delta * Time;
                    HitNormal = (HitLocation - Center).SafeNormal();
                    HitBone = Sphere.Bone;
                }
            }
        }
        if (HitTime < NO_HIT_TIME) {
            Result.Time = HitTime;
            Result.Normal = HitNormal;
            Result.Location = HitLocation;
            Result.Actor = Owner;
            Result.Primitive = 0;
            Result.HitBone = HitBone;
            return 0;
        }
        return 1;
    } else {
        return UPrimitive::LineCheck(Result, Owner, End, Start, Extent, ExtraNodeFlags,
                                     TraceFlags);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LineCheck(USkeletalMesh *Mesh, FCheckResult &Result, AActor *Owner, FVector *Ends)
{
    Mesh->USkeletalMesh::LineCheck(Result, Owner, Ends[0], Ends[1], Ends[2], 0, 0);
    Mesh->USkeletalMesh::LineCheck(Result, Owner, Ends[1], Ends[0], Ends[2], 1, 1);
}
