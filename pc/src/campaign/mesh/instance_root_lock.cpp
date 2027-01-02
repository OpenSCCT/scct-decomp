// instance_root_lock.cpp -- takes the movement of the root out of the bones and sums it over the channels
#include "../actor/actor.h"
#include "../math/app_math.h"
#include "../math/quat_conversions.h"
#include "skeletal_mesh.h"

// USkeletalMeshInstance::GetRootMotionFromStart: how far the animations have moved the root since
// their first frames, blended over the channels. The name is invented.
UBOOL USkeletalMeshInstance::GetRootMotionFromStart(FVector &Move, FRotator &Turn)
{
    Move = GDefaultVector;
    Turn = FRotator(0, 0, 0);
    if (!bRootLocked)
        return 0;
    for (INT i = 0; i < Channels.Num(); i++) {
        FVector Position;
        FVector StartPosition;
        FRotator Rotation;
        FRotator StartRotation;
        if (GetRootTrack(Position, Rotation, i) && GetRootTrackStart(StartPosition, StartRotation, i)) {
            if (i == 0) {
                Move = Position - StartPosition;
                Turn = Rotation - StartRotation;
            } else {
                Move = InterpolateVector(Channels(i).BlendAlpha, Move, Position - StartPosition);
                Turn = InterpolateRotator(Channels(i).BlendAlpha, Rotation - StartRotation, Turn);
            }
        }
    }
    return 1;
}

// USkeletalMeshInstance::LockRootTrack: gives the movement of the root to the actor, or back to the
// bones. The name comes from the native.
INT USkeletalMeshInstance::LockRootTrack(UBOOL bLock)
{
    if (bLock) {
        if (bRootLocked)
            return 0;
        ULodMesh *Mesh = (ULodMesh *)GetMesh();
        AActor *Actor = GetActor();
        if (!Actor)
            return 0;
        FVector Position;
        FRotator Rotation;
        if (GetRootTrack(Position, Rotation, 0)) {
            Channels(0).LastRootPosition = Position;
            Channels(0).LastRootMove = GDefaultVector;
            Channels(0).LastRootRotation = Rotation;
            Channels(0).LastRootTurn = FRotator(0, 0, 0);
        }
        FScale Scale(Mesh->Scale * Actor->DrawScale * Actor->DrawScale3D, 0.f, SHEER_None);
        if (bNoPivot)
            RootLockCoords = GMath.UnitCoords * Actor->Location * Actor->Rotation * Scale;
        else
            RootLockCoords = GMath.UnitCoords * Actor->Location * Actor->Rotation * Mesh->RotOrigin * Scale;
        bRootLocked = 1;
    } else {
        RootMove = FVector(0.f, 0.f, 0.f);
        RootTurn = FRotator(0, 0, 0);
        bRootLocked = 0;
    }
    return 1;
}
