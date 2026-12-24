// actor_natives.cpp -- movement, traces, noise.

#include "../script/script_frame.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "actor.h"
#include "controllers.h"
#include "pawns.h"
#include "../engine/engine.h"
#include "../level/level.h"
#include "../mesh/skeletal_mesh.h"
#include "../engine/viewport.h"
#include "level_infos.h"
#include "../sound/audio_subsystem.h"

// Campaign natives: movement, traces, noise and animation queries

// AActor::execGetAnimParams
void AActor::execGetAnimParams(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_NAME_REF(OutSeqName);
    P_GET_FLOAT_REF(OutAnimFrame);
    P_GET_FLOAT_REF(OutAnimRate);
    P_GET_FLOAT_REF(OutAnimBlend);
    P_FINISH;
    *OutSeqName = NAME_None;
    *OutAnimFrame = 0.0f;
    *OutAnimRate = 0.0f;
    *OutAnimBlend = 0.0f;
    if (Mesh)
    {
        Mesh->MeshGetInstance(this);
        *OutSeqName = MeshInstance->GetActiveAnimSequence(Channel);
        *OutAnimFrame = MeshInstance->GetActiveAnimFrame(Channel);
        *OutAnimRate = MeshInstance->GetActiveAnimRate(Channel);
        *OutAnimBlend = MeshInstance->GetActiveAnimBlend(Channel);
    }
}

// AActor::execAttachToBone
void AActor::execAttachToBone(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Attachment);
    P_GET_NAME(BoneName);
    P_GET_INT_OPTX(Slot, -1);
    P_GET_INT(Channel);
    P_GET_NAME(DASource);
    P_GET_NAME(DATarget);
    P_GET_NAME(DATransition);
    P_GET_VECTOR_OPTX(DATransitionRelPos, GDefaultVector);
    P_GET_ROTATOR_OPTX(DATransitionRelRot, FRotator(0, 0, 0));
    P_FINISH;
    *(DWORD *)Result = AttachToBone(Attachment, BoneName, Slot, Channel, DASource, DATarget,
                                     DATransition, DATransitionRelPos, DATransitionRelRot);
}

// AActor::execDistancePointToLine
void AActor::execDistancePointToLine(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Point);
    P_GET_VECTOR_REF(LineOrigin);
    P_GET_VECTOR_REF(LineDir);
    P_FINISH;
    *(FLOAT *)Result = PointToLineDistance(Point, *LineOrigin, *LineDir);
}

// AController::execEAdjustJump
void AController::execEAdjustJump(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(BaseZ);
    P_GET_FLOAT(XYSpeed);
    P_FINISH;
    if (Pawn)
        *(FVector *)Result = Pawn->SuggestJumpVelocity(Destination, XYSpeed, BaseZ);
    else
        *(FVector *)Result = GDefaultVector;
}

// AActor::execMove
void AActor::execMove(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Delta);
    P_FINISH;
    FCheckResult Hit(1.0f);
    *(DWORD *)Result = XLevel->MoveActor(this, Delta, Rotation, Hit);
}

// AActor::execFastTrace
void AActor::execFastTrace(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(TraceEnd);
    P_GET_VECTOR(TraceStart);
    P_GET_BYTE(TraceFlags);
    P_GET_UBOOL(bOption);
    P_FINISH;
    *(DWORD *)Result = FastTraceCheck(TraceEnd, TraceStart, FVector(0, 0, 0), TraceFlags, bOption);
}

// AActor::execAddSoundRequest
// Parameters after the sound are named by position; the script declaration is not decoded yet.
void AActor::execAddSoundRequest(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_GET_BYTE(Slot);
    P_GET_FLOAT(Value1);
    P_GET_FLOAT(Value2);
    P_GET_INT(Flags);
    P_FINISH;
    if (Sound)
    {
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio)
            Audio->AddSoundRequest(this, Sound, Slot, Value1, Value2, Flags);
    }
}

// AActor::execMakeNoise
void AActor::execMakeNoise(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Loudness);
    P_GET_BYTE(NoiseType);
    P_GET_VECTOR(NoiseLocation);
    P_GET_OBJECT(AActor, NoiseMaker);
    P_GET_VECTOR_OPTX(Direction, GDefaultVector);
    P_GET_OBJECT(AActor, NoiseSource);
    P_FINISH;
    MakeNoise(Loudness, NoiseType, NoiseLocation, NoiseMaker, Direction, NoiseSource, 1);
}

// Latent completion of actor interpolation

// AActor::execPollFinishInterpolation
void AActor::execPollFinishInterpolation(FFrame &Stack, RESULT_DECL)
{
    if (!bInterpolating)
        GetStateFrame()->LatentAction = 0;
}

// Campaign natives: spawning, sound and traces

// AActor::execTrace
// Parameters after Material are named by position; the script declaration is not decoded yet.
void AActor::execTrace(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(HitLocation);
    P_GET_VECTOR_REF(HitNormal);
    P_GET_VECTOR(TraceEnd);
    P_GET_VECTOR_OPTX(TraceStart, Location);
    P_GET_VECTOR_OPTX(Extent, GDefaultVector);
    P_GET_OBJECT_REF(UMaterial, Material);
    P_GET_BYTE(TraceFlags);
    P_GET_INT(Option8);
    P_GET_INT(Option10);
    P_FINISH;
    *(AActor **)Result = TraceCheck(*HitLocation, *HitNormal, TraceEnd, TraceStart, Extent, Material,
                                    TraceFlags, Option8, 0, Option10);
}

// AActor::execTraceBone
void AActor::execTraceBone(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME_REF(HitBone);
    P_GET_VECTOR_REF(HitLocation);
    P_GET_VECTOR_REF(HitNormal);
    P_GET_VECTOR(TraceEnd);
    P_GET_VECTOR_OPTX(TraceStart, Location);
    P_GET_OBJECT_REF(UMaterial, Material);
    P_GET_INT(TraceFlags);
    P_FINISH;
    *(AActor **)Result = TraceBoneCheck(*HitBone, *HitLocation, *HitNormal, TraceEnd, TraceStart, Material,
                                        TraceFlags, 0);
}

// AActor::execPlaySound
// Parameters after Volume are named by position; the script declaration is not decoded yet.
void AActor::execPlaySound(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_GET_BYTE(Slot);
    P_GET_FLOAT(Volume);
    P_GET_BYTE(Option4);
    P_GET_FLOAT(Option5);
    P_GET_FLOAT(Option6);
    P_GET_UBOOL(bOwned);
    P_FINISH;
    if (!Sound || (XLevel->GetLevelInfo()->bStartup))
        return;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (!Audio || !Audio->GetViewport()->Actor)
        return;
    if (bOwned && bIsPawn)
    {
        PlayOwnedSound(Sound, Slot);
        return;
    }
    *(DWORD *)Result = PlayActorSound(Sound, Slot, Volume, Option4, Option5, Option6);
}

// AActor::execSpawn
void AActor::execSpawn(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, SpawnClass);
    P_GET_OBJECT(AActor, SpawnOwner);
    P_GET_NAME(SpawnName);
    P_GET_VECTOR_OPTX(SpawnLocation, Location);
    P_GET_ROTATOR_OPTX(SpawnRotation, Rotation);
    P_FINISH;
    AActor *Spawned = SpawnClass ? GetLevel()->SpawnActor(SpawnClass, NAME_None, SpawnLocation, SpawnRotation, 0, 0, 0, SpawnOwner, Instigator) : 0;
    if (Spawned)
        Spawned->Tag = SpawnName;
    *(AActor **)Result = Spawned;
}
