// versus_sbase_animated_mesh_link.cpp -- link context of ASAnimatedMesh::MoveByRootMotion: the
// callees whose bodies the link needs to see
#include "versus_sbase_animated_mesh.h"

inline FRotator MakeRotator(INT Pitch, INT Yaw, INT Roll)
{
    FRotator R;
    R.Roll = Roll;
    R.Pitch = Pitch;
    R.Yaw = Yaw;
    return R;
}

// USkeletalMeshInstance::ConsumeYawDelta, 0xb7f30, with this file's member names
FRotator USkeletalMeshInstance::ConsumeYawDelta()
{
    INT Delta = OldRootRotation.Yaw - RootRotation.Yaw;
    OldRootRotation = RootRotation;
    UMeshAnimation *Anim = AnimLinkups[Channels->LinkupIndex].Anim;
    FMotionChunk *Move;
    if (Anim && (Move = Anim->GetMovement(Channels->Sequence)) != 0 && Move->unk_48 == 0) {
        if (Channels->bBackwards)
            Delta = -Delta;
    } else if (!Channels->bBackwards) {
        Delta = -Delta;
    }
    return MakeRotator(0, Delta, 0);
}

UBOOL MoveActorTo(ULevel *Level, AActor *Actor, FLOAT Distance, INT Angles, FCheckResult *Hit,
                  UBOOL bTest);

// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780. This body only reads what it is given,
// fills in Hit and keeps no address.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnused)
{
    FCheckResult Result = Hit;
    UBOOL bMoved = MoveActorTo(this, Actor, Delta.X + Delta.Y + Delta.Z,
                               NewRotation.Pitch + NewRotation.Yaw + NewRotation.Roll, &Result,
                               bTest | bIgnorePawns | bIgnoreBases | bNoFail | bUnused);
    Hit = Result;
    return bMoved;
}

// Scaffolding for the link: the escaped member pointer holds MoveActor to the member convention.
void Escape(void *);
void Driver_AnimatedMeshLink()
{
    UBOOL (ULevel::*Move)(AActor *, const FVector &, const FRotator &, FCheckResult &, UBOOL, UBOOL,
                          UBOOL, UBOOL, UBOOL) = &ULevel::MoveActor;
    Escape(&Move);
}
