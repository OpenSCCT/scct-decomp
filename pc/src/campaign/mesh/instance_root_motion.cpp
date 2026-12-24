// instance_root_motion.cpp -- how an animation moves the root bone or the whole actor
#include "../actor/actor.h"
#include "../math/quat_conversions.h"
#include "../math/app_math.h"
#include "skeletal_mesh.h"

// USkeletalMeshInstance::CoordsFromSpace: Coords are given inside Space, the result where Space is given. The name is
// invented.
FCoords USkeletalMeshInstance::CoordsFromSpace(const FCoords &Coords, const FCoords &Space)
{
    FCoords Result = Coords.Transpose() * Space;
    Result.Origin = Coords.Origin.TransformPointBy(Space);
    return Result;
}

// USkeletalMeshInstance::CoordsToSpace: the way back. The name is invented.
FCoords USkeletalMeshInstance::CoordsToSpace(const FCoords &Coords, const FCoords &Space)
{
    FCoords Result = Space.Inverse() * Coords;
    Result.Origin = Coords.Origin.TransformPointBy(Space.Inverse());
    return Result;
}

// USkeletalMeshInstance::PivotCoordsFromSpace: CoordsFromSpace after a pivot. The name is invented.
FCoords USkeletalMeshInstance::PivotCoordsFromSpace(const FCoords &Coords, const FCoords &Pivot, const FCoords &Space)
{
    FCoords Turned = Coords.ApplyPivot(Pivot);
    return CoordsFromSpace(Turned, Space);
}

// USkeletalMeshInstance::PivotCoordsToSpace: the way back. The name is invented.
FCoords USkeletalMeshInstance::PivotCoordsToSpace(const FCoords &Coords, const FCoords &Pivot, const FCoords &Space)
{
    FCoords Turned = CoordsToSpace(Coords, Space);
    return Turned.PivotInverse(Pivot);
}

// MirrorRoot: a place of the root for the mirrored mesh. The coordinates are never read. The name is invented.
void MirrorRoot(FVector &Position, FRotator &Rotation)                                      // 0xd2980
{
    FCoords Coords = GMath.UnitCoords;
    Coords /= Rotation;
    Rotation.Yaw = -Rotation.Yaw;
    Position.X = -Position.X;
}

// USkeletalMeshInstance::ResetRootBone: the root bone stays where it is in the world after the actor was moved. The name is
// the one of the native.
void USkeletalMeshInstance::ResetRootBone()
{
    FCoords Root;
    Root = FCoords(BoneQuats(0));
    Root.Origin = BonePositions(0);
    FCoords World = CoordsFromSpace(Root, RootCoords);
    ULodMesh *Mesh = (ULodMesh *)GetMesh();
    FCoords Local;
    if (bNoPivot)
        Local = GMath.UnitCoords * Owner->Location * Owner->Rotation;
    else
        Local = GMath.UnitCoords * (Owner->Location + Owner->PrePivot) * Owner->Rotation * Mesh->RotOrigin;
    FCoords Result = CoordsToSpace(World, Local);
    BoneQuats(0) = MatrixToQuat(Result.Matrix());
    BonePositions(0) = Result.Origin;
}

// USkeletalMeshInstance::GetRootTrack: where the animation of a channel has moved the actor. The name is invented.
UBOOL USkeletalMeshInstance::GetRootTrack(FVector &Position, FRotator &Rotation, INT Channel)
{
    if (!Channels.Num() || !AnimSets.Num())
        return 0;
    FAnimChannel &Chan = Channels(Channel);
    FMotionChunk *Movement = AnimSets(Chan.AnimSet)->GetMovement(Chan.AnimSequence);
    if (Movement && Movement->RootTrack.TimeBytes) {
        FQuat Quat;
        GetTrackKey(Movement->RootTrack, Movement->TrackTime,
                    GetTrackTime(Chan.bBackward, Chan.bLooping, Chan.AnimFrame, Chan.AnimLast, Movement->TrackTime), Quat,
                    Position, 0, 1, Movement->Flags & MOTION_WordTimes);
        Rotation = QuatToRotator(Quat);
        if (bMirrored)
            MirrorRoot(Position, Rotation);
        return 1;
    }
    return 0;
}

// USkeletalMeshInstance::GetRootTrackStart: the same for the first frame. The name is invented.
UBOOL USkeletalMeshInstance::GetRootTrackStart(FVector &Position, FRotator &Rotation, INT Channel)
{
    FAnimChannel &Chan = Channels(Channel);
    FMotionChunk *Movement = AnimSets(Chan.AnimSet)->GetMovement(Chan.AnimSequence);
    if (Movement && Movement->RootTrack.TimeBytes) {
        FQuat Quat;
        GetTrackKey(Movement->RootTrack, Movement->TrackTime, 0.f, Quat, Position, 0, 1, Movement->Flags & MOTION_WordTimes);
        Rotation = QuatToRotator(Quat);
        if (bMirrored)
            MirrorRoot(Position, Rotation);
        return 1;
    }
    return 0;
}

// USkeletalMeshInstance::GetOtherTrack: a further track of an animation at its beginning, its end or now. The name is
// invented.
UBOOL USkeletalMeshInstance::GetOtherTrack(BYTE Moment, INT Index, FVector &Position, FRotator &Rotation, FQuat &Quat,
                                           FLOAT &Alpha, UBOOL &bBackward, INT Channel)
{
    Alpha = -1.f;
    if (Channels.Num() && AnimSets.Num()) {
        if (Channel >= Channels.Num())
            return 0;
        FAnimChannel &Chan = Channels(Channel);
        FMotionChunk *Movement = AnimSets(Chan.AnimSet)->GetMovement(Chan.AnimSequence);
        if (!Movement)
            return 0;
        if (Index < 0 || Index >= Movement->OtherTracks.Num())
            return 0;
        FAnalogTrackSmall &Track = Movement->OtherTracks(Index);
        if (!Track.TimeBytes)
            return 0;
        FLOAT Time;
        if (Moment == 2) {
            Time = GetTrackTime(Chan.bBackward, Chan.bLooping, Chan.AnimLast, Chan.AnimLast, Movement->TrackTime);
            Alpha = 1.f;
        } else if (Moment == 1) {
            Time = GetTrackTime(Chan.bBackward, Chan.bLooping, 0.f, Chan.AnimLast, Movement->TrackTime);
            Alpha = 0.f;
        } else {
            Time = GetTrackTime(Chan.bBackward, Chan.bLooping, Chan.AnimFrame, Chan.AnimLast, Movement->TrackTime);
            Alpha = Chan.AnimFrame / Chan.AnimLast;
        }
        GetTrackKey(Track, Movement->TrackTime, Time, Quat, Position, 0, 1, Movement->Flags & MOTION_WordTimes);
        Rotation = QuatToRotator(Quat);
        bBackward = Chan.bBackward;
        if (Chan.bBackward)
            Alpha = 1.f - Alpha;
        if (bMirrored)
            MirrorRoot(Position, Rotation);
        return 1;
    }
    return 0;
}
