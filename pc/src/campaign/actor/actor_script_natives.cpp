// actor_script_natives.cpp -- script natives of AActor that place, time, move and light an actor or ask about its sounds
#include "../engine/engine.h"
#include "../engine/map_names.h"
#include "../level/level.h"
#include "../level/model.h"
#include "../level/primitive.h"
#include "../script/script_frame.h"
#include "../script/script_params.h"
#include "../sound/audio_subsystem.h"
#include "latent_actions.h"

// AActor::execBreakPoint: does nothing in this build. The name comes from the native table.
void AActor::execBreakPoint(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(BreakNumber);
    P_FINISH;
}

// AActor::execClearDummyAttach: takes an actor off the helper bone that the scripts bound it to. The
// name comes from the native table.
void AActor::execClearDummyAttach(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Attachment);
    P_FINISH;

    if (Attachment) {
        AActor *Attached = Attachment;
        Attached->AttachmentAnimation = -1;
        Attached->AttachmentAnimationChannel = 0;
    }
}

// AActor::execBackupAttachBone: the script door to BackupAttachBone. The name comes from the native
// table.
void AActor::execBackupAttachBone(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    BackupAttachBone();
}

// AActor::execSetTimer: starts the timer of the actor. The name comes from the native table.
void AActor::execSetTimer(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(NewTimerRate);
    P_GET_UBOOL(bLoop);
    P_FINISH;

    TimerCounter = 0.0f;
    TimerRate = NewTimerRate;
    bTimerLoop = bLoop;
}

// AActor::execApplyDamageImpulse: the script door to ApplyDamageImpulse. The name comes from the
// native table.
void AActor::execApplyDamageImpulse(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(DamageType);
    P_GET_INT(PillTag);
    P_GET_VECTOR(Impulse);
    P_GET_VECTOR(Center);
    P_GET_UBOOL(HighImpact);
    P_FINISH;

    ApplyDamageImpulse(DamageType, PillTag, Impulse, Center, HighImpact);
}

// AActor::execBitOp: combines two numbers bit by bit. 1 is exclusive or, 2 and 4 are or, 3 is and, 5
// clears bits. The name comes from the native table.
void AActor::execBitOp(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(inflag);
    P_GET_INT(inwidth);
    P_GET_INT(inop);
    P_FINISH;

    INT outflag = inflag;
    if (inop == 1)
        outflag = inflag ^ inwidth;
    else if (inop == 2)
        outflag = inflag | inwidth;
    else if (inop == 4)
        outflag = inflag | inwidth;
    else if (inop == 3)
        outflag = inflag & inwidth;
    else if (inop == 5) {
        if (inflag & inwidth)
            outflag = inflag - inwidth;
    }
    *(INT *)Result = outflag;
}

// AActor::execCheckForConversationInterruption: tells the sound system that a conversation may be
// interrupted. The name comes from the native table.
void AActor::execCheckForConversationInterruption(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bStress);
    P_FINISH;

    if (GetLevel()->Engine->Audio) {
        if (bStress)
            GetLevel()->Engine->Audio->CheckForConversationInterruption(1);
        else
            GetLevel()->Engine->Audio->CheckForConversationInterruption(0);
    }
}

// AActor::execCheckForConversationContinuation: tells the sound system that a conversation may go on.
// The name comes from the native table.
void AActor::execCheckForConversationContinuation(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (GetLevel()->Engine->Audio)
        GetLevel()->Engine->Audio->CheckForConversationContinuation();
}

// AActor::execAdd_dBInfo_ToSound: makes a sound of this actor louder or softer. The name comes from
// the native table.
void AActor::execAdd_dBInfo_ToSound(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(dbValue);
    P_GET_OBJECT(USound, Sound);
    P_GET_UBOOL(bMasking);
    P_FINISH;

    if (GetLevel()->Engine->Audio)
        GetLevel()->Engine->Audio->Add_dBInfo_ToSound(this, dbValue, Sound, bMasking);
}

// AActor::execIsOnline: whether this is a multiplayer game over the net. The name comes from the
// native table.
void AActor::execIsOnline(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = GetLevel()->Engine->bMultiplayer && GetLevel()->Engine->bOnline;
}

// AActor::execIsOffline: whether this is a multiplayer game on one machine. The name comes from the
// native table.
void AActor::execIsOffline(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = GetLevel()->Engine->bMultiplayer && !GetLevel()->Engine->bOnline;
}

// AActor::execGetdBValueFromIntensity: how loud a masking intensity is. The name comes from the native
// table.
void AActor::execGetdBValueFromIntensity(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(MI);
    P_FINISH;

    if (GetLevel()->Engine->Audio)
        *(FLOAT *)Result = GetLevel()->Engine->Audio->GetdBValueFromIntensity(MI);
    else
        *(FLOAT *)Result = 0.0f;
}

// AActor::execFastTraceBsp: whether nothing of the level itself lies between two places. The name
// comes from the native table.
void AActor::execFastTraceBsp(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(TraceEnd);
    P_GET_VECTOR_OPTX(TraceStart, Location);
    P_FINISH;

    *(UBOOL *)Result = GetLevel()->Model->FastLineCheck(TraceEnd, TraceStart) != 0;
}

// AActor::execGetBoundingBox: the scaled box around the mesh or around the collision primitive. The
// name comes from the native table.
void AActor::execGetBoundingBox(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(Min);
    P_GET_VECTOR_REF(Max);
    P_GET_UBOOL(bGetCollPrim);
    P_FINISH;

    UPrimitive *BoxMesh = 0;
    if (bGetCollPrim && CollisionPrimitive)
        BoxMesh = (UPrimitive *)CollisionPrimitive;
    else
        BoxMesh = (UPrimitive *)StaticMesh;
    if (BoxMesh) {
        *Min = BoxMesh->BoundingBox.Min * DrawScale * DrawScale3D;
        *Max = BoxMesh->BoundingBox.Max * DrawScale * DrawScale3D;
    }
}

// AActor::execStopSleep: ends a Sleep that the state code waits for. The name comes from the native
// table.
void AActor::execStopSleep(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (GetStateFrame()->LatentAction == LATENT_Sleep)
        LatentFloat = -1.0f;
}

// AActor::execSynchAnim: the script door to SynchAnim. The name comes from the native table.
void AActor::execSynchAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Sequence);
    P_GET_INT(Channel);
    P_GET_UBOOL(bLoop);
    P_GET_FLOAT_OPTX(TweenTime, -1.0f);
    P_GET_FLOAT(BlendAlpha);
    P_GET_NAME(BoneName);
    P_GET_INT(TargetChannel);
    P_GET_UBOOL(bBackward);
    P_GET_UBOOL(bContinueAtFrame);
    P_GET_UBOOL(bForceMatchFrame);
    P_GET_UBOOL(bBlendFollowsTween);
    P_FINISH;

    SynchAnim(Channel, Sequence, TweenTime, bLoop, TargetChannel, BlendAlpha, BoneName, bBackward, bContinueAtFrame,
              bForceMatchFrame, bBlendFollowsTween);
}

// AActor::execFadeAnim: the script door to FadeAnim. The name comes from the native table.
void AActor::execFadeAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_INT(TargetChannel);
    P_GET_FLOAT(BlendAlpha);
    P_GET_FLOAT(FadeOutTime);
    P_GET_UBOOL(ReplaceIfSame);
    P_FINISH;

    FadeAnim(Channel, TargetChannel, BlendAlpha, FadeOutTime, ReplaceIfSame);
}

// AActor::execAddChangedActor: tells the characters that this actor has changed. The name comes from
// the native table.
void AActor::execAddChangedActor(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    AddChangedActor((AIEventType)ChangeType);
}

// AActor::execRemoveChangedActor: takes this actor off the list of changed ones. The name comes from
// the native table.
void AActor::execRemoveChangedActor(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    RemoveChangedActor(0);
}

// AActor::execToWorld: the world place of a place in the axes of the actor. The name comes from the
// native table.
void AActor::execToWorld(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Pos);
    P_FINISH;

    *(FVector *)Result = ToWorld(Pos);
}

// AActor::execToWorldDir: the world direction of a direction in the axes of the actor. The name comes
// from the native table.
void AActor::execToWorldDir(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Pos);
    P_FINISH;

    *(FVector *)Result = ToWorldDir(Pos);
}

// AActor::execToLocal: a world place in the axes of the actor. The name comes from the native table.
void AActor::execToLocal(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Pos);
    P_FINISH;

    *(FVector *)Result = ToLocal(Pos);
}

// AActor::execToLocalDir: a world direction in the axes of the actor. The name comes from the native
// table.
void AActor::execToLocalDir(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Pos);
    P_FINISH;

    *(FVector *)Result = ToLocalDir(Pos);
}

// AActor::execIsRainingOnLocation: whether rain falls on a place. The name comes from the native
// table.
void AActor::execIsRainingOnLocation(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(_Location);
    P_FINISH;

    *(BYTE *)Result = GetLevel()->IsRainingOnLocation(_Location);
}

// AActor::execGetVectorFrom: a direction somewhere in a cone. The name comes from the native table.
void AActor::execGetVectorFrom(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(RotationDir);
    P_GET_INT(ConeAngle);
    P_FINISH;

    *(FVector *)Result = GetVectorFrom(RotationDir, ConeAngle);
}

// AActor::execGetBoneLocation: where a bone of the mesh is. The name comes from the native table.
void AActor::execGetBoneLocation(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(in_BoneName);
    P_FINISH;

    FVector BoneLocation;
    GetBoneLocation(in_BoneName, BoneLocation, 0);
    *(FVector *)Result = BoneLocation;
}

// AActor::execFastPointCheck: whether a box at a place touches nothing. The name comes from the native
// table.
void AActor::execFastPointCheck(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_OPTX(CenterPoint, Location);
    P_GET_VECTOR_OPTX(Extent, GDefaultVector);
    P_GET_BYTE(TraceType);
    P_GET_UBOOL(bNoPawn);
    P_FINISH;

    *(UBOOL *)Result = FastPointCheck(CenterPoint, Extent, TraceType, bNoPawn);
}

// AActor::execSetDASkinGlowIntensity: sets the glow of the skin that the actor shares with its
// attachments. The name comes from the native table.
void AActor::execSetDASkinGlowIntensity(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(_a);
    P_GET_BYTE(_r);
    P_GET_BYTE(_g);
    P_GET_BYTE(_b);
    P_FINISH;

    SetDASkinGlowIntensity(_a, _r, _g, _b);
}

// AActor::execGetCurrentMapName: the name of the map, on request without its ending. The name comes
// from the native table.
void AActor::execGetCurrentMapName(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bStripUnr);
    P_FINISH;

    FString MapName = GetLevel()->URL.Map;
    if (bStripUnr)
        MapName = RemoveMapExtension(MapName);
    *(FString *)Result = MapName;
}

// AActor::execAutonomousPhysics: moves the actor for a time that its script chooses. The name comes
// from the native table.
void AActor::execAutonomousPhysics(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaSeconds);
    P_FINISH;

    Acceleration.X = 0.1f * INT(10.0f * Acceleration.X);
    Acceleration.Y = 0.1f * INT(10.0f * Acceleration.Y);
    Acceleration.Z = 0.1f * INT(10.0f * Acceleration.Z);
    if (Physics)
        performPhysics(DeltaSeconds);
}

// AActor::execFindSlopeRotation: the rotation that lies on a slope. The name comes from the native
// table.
void AActor::execFindSlopeRotation(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(FloorNormal);
    P_GET_ROTATOR(NewRotation);
    P_FINISH;

    *(FRotator *)Result = FindSlopeRotation(FloorNormal, NewRotation);
}
