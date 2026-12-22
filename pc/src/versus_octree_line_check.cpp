// versus_octree_line_check.cpp -- line checks against the actors of the collision octree
//
// A node checks its own actors and passes the line on to its children. The names of the functions
// and members are invented where versus_level_collision_layout.h does not take them from evidence.
#include "versus_level_collision_layout.h"

#define MAX_FLOAT 3.402823466e+38f

// Negate (name invented)
inline void Negate(FLOAT &Value)
{
    Value = -Value;
}

// SideOfPlane (name invented): where a line that runs along a plane meets it, before or after all
// of the line
inline FLOAT SideOfPlane(FLOAT Distance)
{
    if (Distance > 0.f)
        return MAX_FLOAT;
    return -MAX_FLOAT;
}

INT GetOverlappingChildren(const FOctreeNodeBounds *Bounds, const FBox *Box, INT *Out);

// The cube of a child node (0x118170 is the copy the compiler left out of line)
inline FOctreeNodeBounds::FOctreeNodeBounds(const FOctreeNodeBounds &Parent, INT Index)
{
    HalfExtent = Parent.HalfExtent * 0.5f;
    Center.X = (((Index >> 1) & 2) - 1) * HalfExtent + Parent.Center.X;
    Center.Y = ((Index & 2) - 1) * HalfExtent + Parent.Center.Y;
    Center.Z = ((Index & 1) * 2 - 1) * HalfExtent + Parent.Center.Z;
}

// FOctreeNode::ActorNonZeroExtentLineCheck
void FOctreeNode::ActorNonZeroExtentLineCheck(FCollisionOctree *Octree,
                                              const FOctreeNodeBounds *Bounds, DWORD TraceFlags)
{
    UBOOL bShootThrough = TraceFlags & TRACE_ShootThrough;

    for (INT i = 0; i < Actors.Num(); i++) {
        AActor *Actor = Actors(i);
        if (Actor->CollisionTag == Octree->CollisionTag)
            continue;
        Actor->CollisionTag = Octree->CollisionTag;
        if (Actor->bBlockNonZeroExtentTraces && Actor != Octree->ChkActor &&
            !Octree->ChkActor->IsOwnedBy(Actor) &&
            Actor->ShouldTrace(Octree->ChkActor, Octree->ChkTraceFlags) &&
            LineTouchesBox(Actor->OctreeBoxCenter, Actor->OctreeBoxRadii + Octree->ChkExtent,
                           Octree->ChkStart, Octree->ChkDir, Octree->ChkOneOverDir)) {
            FCheckResult Hit(0.f);
            if (Actor->GetPrimitive()->LineCheck(Hit, Actor, Octree->ChkEnd, Octree->ChkStart,
                                                 Octree->ChkExtent, Octree->ChkExtraNodeFlags,
                                                 Octree->ChkTraceFlags) == 0) {
                FCheckResult *NewResult = new(*Octree->ChkMem, 1, 8) FCheckResult(Hit);
                if (Hit.Actor->bBulletGoTru && bShootThrough)
                    NewResult->bNonBlocking = 1;
                NewResult->GetNext() = Octree->ChkResult;
                Octree->ChkResult = NewResult;
                if (Octree->ChkTraceFlags & TRACE_StopAtFirstHit)
                    return;
            }
        }
    }

    if (Children) {
        INT Overlapping[8];
        INT Count = GetOverlappingChildren(Bounds, &Octree->ChkBox, Overlapping);
        for (INT i = 0; i < Count; i++) {
            FOctreeNodeBounds ChildBounds(*Bounds, Overlapping[i]);
            FVector Radii(ChildBounds.HalfExtent + Octree->ChkExtent.X,
                          ChildBounds.HalfExtent + Octree->ChkExtent.Y,
                          ChildBounds.HalfExtent + Octree->ChkExtent.Z);
            if (LineTouchesBox(ChildBounds.Center, Radii, Octree->ChkStart, Octree->ChkDir,
                               Octree->ChkOneOverDir)) {
                Children[Overlapping[i]].ActorNonZeroExtentLineCheck(Octree, &ChildBounds,
                                                                     TraceFlags);
                if (Octree->ChkResult && (Octree->ChkTraceFlags & TRACE_StopAtFirstHit))
                    return;
            }
        }
    }
}

// FCollisionOctree::ActorLineCheck
FCheckResult *FCollisionOctree::ActorLineCheck(FMemStack &Mem, const FVector &End,
                                               const FVector &Start, const FVector &Extent,
                                               DWORD TraceFlags, DWORD ExtraNodeFlags,
                                               AActor *SourceActor)
{
    CollisionTag++;
    ChkMem = &Mem;
    ChkResult = 0;
    ChkEnd = End;
    ChkStart = Start;
    ChkExtent = Extent;
    ChkTraceFlags = TraceFlags;
    ChkExtraNodeFlags = ExtraNodeFlags;
    ChkActor = SourceActor;
    ChkDir = End - Start;
    ChkOneOverDir = FVector(1.f / ChkDir.X, 1.f / ChkDir.Y, 1.f / ChkDir.Z);
    ChkFirstResult = 0;

    if (Extent.IsZero()) {
        FVector Dir = ChkDir;
        RayOrigin = ChkStart;
        NodeTransform = 0;
        ParallelAxis = 0;

        if (Dir.X < 0.f) {
            Negate(RayOrigin.X);
            Dir.X = -Dir.X;
            NodeTransform |= 4;
        }
        if (Dir.Y < 0.f) {
            Negate(RayOrigin.Y);
            Dir.Y = -Dir.Y;
            NodeTransform |= 2;
        }
        if (Dir.Z < 0.f) {
            Negate(RayOrigin.Z);
            Dir.Z = -Dir.Z;
            NodeTransform |= 1;
        }

        const FVector &Middle = RootNodeBounds.Center;
        FVector Enter;
        FVector Leave;
        if (Dir.X > 0.f) {
            Enter.X = (Middle.X - RootNodeBounds.HalfExtent - RayOrigin.X) * (1.f / Dir.X);
            Leave.X = (Middle.X + RootNodeBounds.HalfExtent - RayOrigin.X) * (1.f / Dir.X);
        } else {
            Enter.X = SideOfPlane(Middle.X - RootNodeBounds.HalfExtent - RayOrigin.X);
            Leave.X = SideOfPlane(Middle.X + RootNodeBounds.HalfExtent - RayOrigin.X);
            ParallelAxis |= 4;
        }
        if (Dir.Y > 0.f) {
            Enter.Y = (Middle.Y - RootNodeBounds.HalfExtent - RayOrigin.Y) * (1.f / Dir.Y);
            Leave.Y = (Middle.Y + RootNodeBounds.HalfExtent - RayOrigin.Y) * (1.f / Dir.Y);
        } else {
            Enter.Y = SideOfPlane(Middle.Y - RootNodeBounds.HalfExtent - RayOrigin.Y);
            Leave.Y = SideOfPlane(Middle.Y + RootNodeBounds.HalfExtent - RayOrigin.Y);
            ParallelAxis |= 2;
        }
        if (Dir.Z > 0.f) {
            Enter.Z = (Middle.Z - RootNodeBounds.HalfExtent - RayOrigin.Z) * (1.f / Dir.Z);
            Leave.Z = (Middle.Z + RootNodeBounds.HalfExtent - RayOrigin.Z) * (1.f / Dir.Z);
        } else {
            Enter.Z = SideOfPlane(Middle.Z - RootNodeBounds.HalfExtent - RayOrigin.Z);
            Leave.Z = SideOfPlane(Middle.Z + RootNodeBounds.HalfExtent - RayOrigin.Z);
            ParallelAxis |= 1;
        }

        if (Max(Max(Enter.X, Enter.Y), Enter.Z) < Max(Max(Leave.X, Leave.Y), Leave.Z))
            RootNode->ActorZeroExtentLineCheck(this, Enter.X, Enter.Y, Enter.Z, Leave.X, Leave.Y,
                                               Leave.Z, &RootNodeBounds, TraceFlags);
        if (TraceFlags & TRACE_SingleResult) {
            ChkResult = ChkFirstResult;
            if (ChkResult)
                ChkResult->GetNext() = 0;
        }
    } else {
        ChkBox = FBox(0);
        ChkBox += Start;
        ChkBox += End;
        ChkBox = FBox(ChkBox.Min - Extent, ChkBox.Max + Extent);
        RootNode->ActorNonZeroExtentLineCheck(this, &RootNodeBounds, TraceFlags);
    }

    if (ChkResult && (TraceFlags & TRACE_SingleResult)) {
        FCheckResult *Nearest = 0;
        FLOAT NearestTime = MAX_FLOAT;
        for (FCheckResult *Result = ChkResult; Result; Result = Result->GetNext()) {
            if (Result->Time < NearestTime) {
                NearestTime = Result->Time;
                Nearest = Result;
            }
        }
        if (Nearest)
            Nearest->GetNext() = 0;
        return Nearest;
    }
    return ChkResult;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_119aa0(FCollisionOctree *Octree, FMemStack *Mem, FVector *V, DWORD *D, AActor *A)
{
    Escape(Octree->ActorLineCheck(*Mem, V[0], V[1], V[2], D[0], D[1], A));
    Escape(Octree->ActorLineCheck(*Mem, V[3], V[4], V[5], D[2], D[3], A));
}
