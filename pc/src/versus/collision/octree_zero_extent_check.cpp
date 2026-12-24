// octree_zero_extent_check.cpp -- the check of a thin line against an octree node
//
// The line is walked child by child in the order it enters them. The names of the functions and
// members are invented where collision/level_collision_layout.h does not take them from evidence.

#include "level_collision_layout.h"

#define MAX_FLOAT 3.402823466e+38f

INT FirstNode(FLOAT EnterX, FLOAT EnterY, FLOAT EnterZ, FLOAT MidX, FLOAT MidY, FLOAT MidZ);

// NextNode (name invented): the child the line enters where it first leaves the present one
static INT NextNode(FLOAT LeaveX, INT NodeX, FLOAT LeaveY, INT NodeY, FLOAT LeaveZ, INT NodeZ)
{
    if (LeaveX < LeaveY) {
        if (LeaveX < LeaveZ)
            return NodeX;
        return NodeZ;
    } else {
        if (LeaveY < LeaveZ)
            return NodeY;
        return NodeZ;
    }
}

// FOctreeNode::ActorZeroExtentLineCheck
void FOctreeNode::ActorZeroExtentLineCheck(FCollisionOctree *Octree, FLOAT EnterX, FLOAT EnterY,
                                           FLOAT EnterZ, FLOAT LeaveX, FLOAT LeaveY, FLOAT LeaveZ,
                                           const FOctreeNodeBounds *Bounds, DWORD TraceFlags)
{
    UBOOL bShootThrough = TraceFlags & TRACE_ShootThrough;

    if (LeaveX < 0.f || LeaveY < 0.f || LeaveZ < 0.f)
        return;
    FLOAT LastTime;
    if ((Octree->ChkTraceFlags & TRACE_SingleResult) && Octree->ChkFirstResult)
        LastTime = Octree->ChkFirstResult->Time;
    else
        LastTime = 1.f;
    if (EnterX > LastTime || EnterY > LastTime || EnterZ > LastTime)
        return;

    for (INT i = 0; i < Actors.Num(); i++) {
        AActor *Actor = Actors(i);
        if (Actor->CollisionTag == Octree->CollisionTag)
            continue;
        Actor->CollisionTag = Octree->CollisionTag;
        if (Actor->bBlockZeroExtentTraces && Actor != Octree->ChkActor &&
            !Octree->ChkActor->IsOwnedBy(Actor) &&
            Actor->ShouldTrace(Octree->ChkActor, Octree->ChkTraceFlags) &&
            LineTouchesBox(Actor->OctreeBoxCenter, Actor->OctreeBoxRadii, Octree->ChkStart,
                           Octree->ChkDir, Octree->ChkOneOverDir)) {
            FCheckResult Hit(0.f);
            if (Actor->GetPrimitive()->LineCheck(Hit, Actor, Octree->ChkEnd, Octree->ChkStart,
                                                 Octree->ChkExtent, Octree->ChkExtraNodeFlags,
                                                 Octree->ChkTraceFlags) == 0) {
                FCheckResult *NewResult = new(*Octree->ChkMem, 1, 8) FCheckResult(Hit);
                if (Hit.Actor->bBulletGoTru && bShootThrough)
                    NewResult->bNonBlocking = 1;
                NewResult->GetNext() = Octree->ChkResult;
                Octree->ChkResult = NewResult;
                if (!Octree->ChkFirstResult || NewResult->Time < Octree->ChkFirstResult->Time)
                    Octree->ChkFirstResult = NewResult;
                if (Octree->ChkTraceFlags & TRACE_StopAtFirstHit)
                    return;
            }
        }
    }

    if (Children) {
        FLOAT MidX = (EnterX + LeaveX) * 0.5f;
        FLOAT MidY = (EnterY + LeaveY) * 0.5f;
        FLOAT MidZ = (EnterZ + LeaveZ) * 0.5f;

        if (Octree->ParallelAxis) {
            if (Octree->ParallelAxis & 4)
                MidX = Octree->RayOrigin.X < Bounds->Center.X ? MAX_FLOAT : -MAX_FLOAT;
            if (Octree->ParallelAxis & 2)
                MidY = Octree->RayOrigin.Y < Bounds->Center.Y ? MAX_FLOAT : -MAX_FLOAT;
            if (Octree->ParallelAxis & 1)
                MidZ = Octree->RayOrigin.Z < Bounds->Center.Z ? MAX_FLOAT : -MAX_FLOAT;
        }

        INT Node = FirstNode(EnterX, EnterY, EnterZ, MidX, MidY, MidZ);
        do {
            FOctreeNodeBounds ChildBounds(*Bounds, Node ^ Octree->NodeTransform);
            switch (Node) {
            case 0:
                Children[Octree->NodeTransform].ActorZeroExtentLineCheck(
                    Octree, EnterX, EnterY, EnterZ, MidX, MidY, MidZ, &ChildBounds, TraceFlags);
                Node = NextNode(MidX, 4, MidY, 2, MidZ, 1);
                break;
            case 1:
                Children[1 ^ Octree->NodeTransform].ActorZeroExtentLineCheck(
                    Octree, EnterX, EnterY, MidZ, MidX, MidY, LeaveZ, &ChildBounds, TraceFlags);
                Node = NextNode(MidX, 5, MidY, 3, LeaveZ, 8);
                break;
            case 2:
                Children[2 ^ Octree->NodeTransform].ActorZeroExtentLineCheck(
                    Octree, EnterX, MidY, EnterZ, MidX, LeaveY, MidZ, &ChildBounds, TraceFlags);
                Node = NextNode(MidX, 6, LeaveY, 8, MidZ, 3);
                break;
            case 3:
                Children[3 ^ Octree->NodeTransform].ActorZeroExtentLineCheck(
                    Octree, EnterX, MidY, MidZ, MidX, LeaveY, LeaveZ, &ChildBounds, TraceFlags);
                Node = NextNode(MidX, 7, LeaveY, 8, LeaveZ, 8);
                break;
            case 4:
                Children[4 ^ Octree->NodeTransform].ActorZeroExtentLineCheck(
                    Octree, MidX, EnterY, EnterZ, LeaveX, MidY, MidZ, &ChildBounds, TraceFlags);
                Node = NextNode(LeaveX, 8, MidY, 6, MidZ, 5);
                break;
            case 5:
                Children[5 ^ Octree->NodeTransform].ActorZeroExtentLineCheck(
                    Octree, MidX, EnterY, MidZ, LeaveX, MidY, LeaveZ, &ChildBounds, TraceFlags);
                Node = NextNode(LeaveX, 8, MidY, 7, LeaveZ, 8);
                break;
            case 6:
                Children[6 ^ Octree->NodeTransform].ActorZeroExtentLineCheck(
                    Octree, MidX, MidY, EnterZ, LeaveX, LeaveY, MidZ, &ChildBounds, TraceFlags);
                Node = NextNode(LeaveX, 8, LeaveY, 8, MidZ, 7);
                break;
            case 7:
                Children[7 ^ Octree->NodeTransform].ActorZeroExtentLineCheck(
                    Octree, MidX, MidY, MidZ, LeaveX, LeaveY, LeaveZ, &ChildBounds, TraceFlags);
                Node = 8;
                break;
            }
        } while (Node < 8);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_FOctreeNode_ActorZeroExtentLineCheck(FOctreeNode *Node, FCollisionOctree *Octree, const FLOAT *T,
                   const FOctreeNodeBounds *Bounds, DWORD TraceFlags)
{
    Node->ActorZeroExtentLineCheck(Octree, T[0], T[1], T[2], T[3], T[4], T[5], Bounds, TraceFlags);
}

// The link reads the functions below as context. Other sources record them.

// FOctreeNodeBounds::FOctreeNodeBounds
__declspec(noinline) FOctreeNodeBounds::FOctreeNodeBounds(const FOctreeNodeBounds &Parent, INT Index)
{
    HalfExtent = Parent.HalfExtent * 0.5f;
    Center.X = (((Index >> 1) & 2) - 1) * HalfExtent + Parent.Center.X;
    Center.Y = ((Index & 2) - 1) * HalfExtent + Parent.Center.Y;
    Center.Z = ((Index & 1) * 2 - 1) * HalfExtent + Parent.Center.Z;
}

// FirstNode
__declspec(noinline) INT FirstNode(FLOAT tx0, FLOAT ty0, FLOAT tz0, FLOAT txm, FLOAT tym, FLOAT tzm)
{
    INT Answer = 0;
    if (tx0 > ty0)
    {
        if (tx0 > tz0) // plane YZ
        {
            if (tym < tx0)
                Answer |= 2;
            if (tzm < tx0)
                Answer |= 1;
            return Answer;
        }
        // plane XY
        if (txm < tz0)
            Answer |= 4;
        if (tym < tz0)
            Answer |= 2;
        return Answer;
    }
    else
    {
        if (ty0 > tz0) // plane XZ
        {
            if (txm < ty0)
                Answer |= 4;
            if (tzm < ty0)
                Answer |= 1;
            return Answer;
        }
        // plane XY
        if (txm < tz0)
            Answer |= 4;
        if (tym < tz0)
            Answer |= 2;
        return Answer;
    }
}
