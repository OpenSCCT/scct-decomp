// echelon_pawn_script_functions.cpp -- the functions of AEPawn that scripts call
// Their names, numbers and parameters come from the retail script packages. A method that a native calls has
// the name of the native.

#include "../../actor/level_infos.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../materials/material.h"
#include "../../math/app_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../script/script_params.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../objects/flash_light.h"
#include "../objects/gameplay_object.h"
#include "../player/echelon_player_controller.h"
#include "echelon_pawn.h"


// AEPawn::execIsFading (0x27c010) -- script native 2515.
void AEPawn::execIsFading(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = IsFading();
}

// AEPawn::execChooseDeath (0x27c3a0) -- script native 1196.
void AEPawn::execChooseDeath(FFrame &Stack, void *const Result)
{
    P_GET_INT(PillTag);
    P_GET_VECTOR(Momentum);
    P_GET_BYTE(DamageType);
    P_FINISH;

    ChooseDeath(PillTag, Momentum, (EDamageType)DamageType);
}

// AEPawn::execReachedDestination (0x27e170) -- script native 1503.
void AEPawn::execReachedDestination(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Direction);
    P_GET_OBJECT(AActor, GoalActor);
    P_FINISH;

    *(DWORD *)Result = ReachedDestination(Direction, GoalActor, 0);
}

// AEPawn::execGetRotationVector (0x27e380) -- script native 1194.
void AEPawn::execGetRotationVector(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(FVector *)Result = (GMath.UnitCoords / Rotation).XAxis;
}

// AEPawn::execApplyHavokImpulse (0x27e570) -- script native 1006.
void AEPawn::execApplyHavokImpulse(FFrame &Stack, void *const Result)
{
    P_GET_INT(havokIndex);
    P_GET_VECTOR(Impulse);
    P_FINISH;

    ApplyHavokImpulse(havokIndex, Impulse);
}

// AEPawn::execSetNumFeetIKFloorNormal (0x27f8d0) -- script native 2516.
void AEPawn::execSetNumFeetIKFloorNormal(FFrame &Stack, void *const Result)
{
    P_GET_INT(in_num);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        if (MeshInstance)
            ((USkeletalMeshInstance *)MeshInstance)->SetNumFeetIKFloorNormal(in_num);
    }
}

// AEPawn::execStartLipSynch (0x2807d0) -- script native 1167.
void AEPawn::execStartLipSynch(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(USound, _hSound);
    P_FINISH;

    if (_hSound)
        StartLipSynch(_hSound, 2);
}

// AEPawn::execGetAnchorForLocation (0x280a10) -- script native 1552.
void AEPawn::execGetAnchorForLocation(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(oLocation);
    P_FINISH;

    *(ANavigationPoint **)Result = GetAnchorForLocation(oLocation);
}

// AEPawn::execSpawnSplash (0x280e20) -- script native 2521.
void AEPawn::execSpawnSplash(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(leftfoot);
    P_GET_BYTE(Type);
    P_FINISH;

    UMaterial *Material = 0;
    FVector Normal;
    FVector Location;
    GetSurfaceUnderFoot(&Material, 0, &Location, &Normal);
    if (Material && (Material->SurfaceType == SURFACE_MediumWater || Material->SurfaceType == SURFACE_WaterPuddle)) {
        if (Type == 0)
            SpawnSplashEmitter(((AEchelonLevelInfo *)Level)->DefaultFootstepWater, Location, Normal);
        if (Type == 1)
            SpawnSplashEmitter(((AEchelonLevelInfo *)Level)->DefaultFootstepWaterSmall, Location, Normal);
        if (Type == 2)
            SpawnSplashEmitter(((AEchelonLevelInfo *)Level)->DefaultFootstepWaterHuge, Location, Normal);
    }
}

// AEPawn::execSetRunningState (0x281170) -- script native 1699.
void AEPawn::execSetRunningState(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (SoundWalkingRatio <= 0.65) {
        if (bIsCrouched)
            LastAction = 0;
        else
            LastAction = 1;
    } else {
        if (bIsCrouched)
            LastAction = 2;
        else
            LastAction = 3;
    }
}

// AEPawn::IsBodyEffected -- whether an effect that does not end by itself plays on the body. The method has no
// copy of its own in retail.
inline UBOOL AEPawn::IsBodyEffected()
{
    for (INT i = 0; i < 5; i++) {
        if (BodyEffects[i].BodyEmitter && !BodyEffects[i].BodyEmitter->AutoDestroy)
            return 1;
    }
    return 0;
}

// AEPawn::execIsBodyEffected (0x2816a0) -- script native 1009.
void AEPawn::execIsBodyEffected(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = IsBodyEffected();
}

// AEPawn::execIsDisableFeetIKFlag (0x281710) -- script native 2519.
void AEPawn::execIsDisableFeetIKFlag(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = 0;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        if (MeshInstance && (((USkeletalMeshInstance *)MeshInstance)->GetFlags4000() & 0x4000))
            *(DWORD *)Result = 1;
    }
}

// AEPawn::execGetAttachedItems (0x2817d0) -- script native 2523.
void AEPawn::execGetAttachedItems(FFrame &Stack, void *const Result)
{
    P_GET_NAME(BoneOrTagName);
    P_FINISH;

    AActor *Item = 0;
    for (INT i = 0; i < Attached.Num(); i++) {
        AActor *Actor = Attached(i);
        if (Actor && Actor->bIsGamePlayObject && Actor->bAttachViaSkel && Actor->AttachmentBone == BoneOrTagName) {
            Item = Actor;
            break;
        }
    }
    *(AActor **)Result = Item;
}

// AEPawn::execGetDummyAttachedItems (0x281880) -- script native 2524.
void AEPawn::execGetDummyAttachedItems(FFrame &Stack, void *const Result)
{
    P_GET_INT(Channel);
    P_GET_INT(DummyIndex);
    P_FINISH;

    AActor *Item = 0;
    for (INT i = 0; i < Attached.Num(); i++) {
        AActor *Actor = Attached(i);
        if (Actor && Actor->bIsGamePlayObject && Actor->AttachmentAnimation != -1 &&
            Actor->AttachmentAnimationChannel == DummyIndex) {
            Item = Actor;
            break;
        }
    }
    *(AActor **)Result = Item;
}

// AEPawn::execLookAt (0x2821a0) -- script native 1106.
void AEPawn::execLookAt(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Type);
    P_GET_VECTOR(viewDir);
    P_GET_VECTOR(originalDir);
    P_GET_FLOAT(minHoriAngle);
    P_GET_FLOAT(maxHoriAngle);
    P_GET_FLOAT(minVertAngle);
    P_GET_FLOAT(maxVertAngle);
    P_FINISH;

    LookAt((eLookAtType)Type, viewDir, originalDir, minHoriAngle, maxHoriAngle, minVertAngle, maxVertAngle);
}

// AEPawn::execAimAt (0x2822e0) -- script native 1108.
void AEPawn::execAimAt(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Type);
    P_GET_VECTOR(viewDir);
    P_GET_VECTOR(originalDir);
    P_GET_FLOAT(minHoriAngle);
    P_GET_FLOAT(maxHoriAngle);
    P_GET_FLOAT(minVertAngle);
    P_GET_FLOAT(maxVertAngle);
    P_FINISH;

    AimAt((eAimAtType)Type, viewDir, originalDir, minHoriAngle, maxHoriAngle, minVertAngle, maxVertAngle);
}

// AEPawn::execRecoil (0x282dd0) -- script native 1113.
void AEPawn::execRecoil(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(aimDir);
    P_GET_FLOAT(RecoilStrength);
    P_GET_FLOAT(RecoilAngle);
    P_GET_FLOAT(Alpha);
    P_GET_FLOAT(FadeIn);
    P_GET_FLOAT(FadeOut);
    P_FINISH;

    Recoil(aimDir, RecoilStrength, RecoilAngle, Alpha, FadeIn, FadeOut);
}

// AEPawn::execTagAnim (0x283770) -- script native 2517.
void AEPawn::execTagAnim(FFrame &Stack, void *const Result)
{
    P_GET_NAME(inTagName);
    P_GET_ROTATOR(in_rotateto);
    P_GET_VECTOR(in_posto);
    P_GET_FLOAT(in_time);
    P_GET_FLOAT(in_alpha);
    P_GET_UBOOL(in_reset);
    P_FINISH;

    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->TagAnim(inTagName, in_rotateto, in_posto, in_time, in_alpha, in_reset == 1);
}

// AEPawn::execRotateTowardsRotator (0x283950) -- script native 3052.
void AEPawn::execRotateTowardsRotator(FFrame &Stack, void *const Result)
{
    P_GET_ROTATOR(Target);
    P_GET_INT(turnSpeed);
    P_GET_FLOAT(Damping);
    P_FINISH;

    *(DWORD *)Result = RotateTowardsRotator(Target, turnSpeed, Damping);
}

// AEPawn::execResetRelax (0x284ae0) -- script native 1703.
void AEPawn::execResetRelax(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT_OPTX(in_time, 0.3f);
    P_FINISH;

    ResetRelax(in_time);
}

// AEPawn::execIsAnimTweening (0x284cf0) -- script native 1549.
void AEPawn::execIsAnimTweening(FFrame &Stack, void *const Result)
{
    P_GET_INT(in_channel);
    P_FINISH;

    Mesh->MeshGetInstance(this);
    *(DWORD *)Result = Cast<USkeletalMeshInstance>(MeshInstance)->IsAnimTweening(in_channel);
}

// AEPawn::execCopyAnimation (0x286fd0) -- script native 2301.
void AEPawn::execCopyAnimation(FFrame &Stack, void *const Result)
{
    P_GET_INT(FromChannel);
    P_GET_INT(ToChannel);
    P_FINISH;

    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->CopyChannel(FromChannel, ToChannel);
}

// AEPawn::execFadeAll (0x288370) -- script native 1660.
void AEPawn::execFadeAll(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(in_alpha);
    P_GET_FLOAT(in_time);
    P_FINISH;

    FadeAll(in_alpha, in_time);
}

// AEPawn::execLoopAnimOnly (0x288400) -- script native 1533.
void AEPawn::execLoopAnimOnly(FFrame &Stack, void *const Result)
{
    P_GET_NAME(Sequence);
    P_GET_FLOAT_OPTX(Rate, 1.0f);
    P_GET_FLOAT(TweenTime);
    P_GET_UBOOL(bBackward);
    P_GET_UBOOL(bContinueAtFrame);
    P_GET_UBOOL(bSkipTweenTarget);
    P_FINISH;

    LoopAnimOnly(Sequence, Rate, TweenTime, bBackward, bContinueAtFrame, bSkipTweenTarget);
}

// AEPawn::execPlayBlend (0x288520) -- script native 1542.
// BUG: the native reads the structure anims into a pointer and hands that pointer on.
void AEPawn::execPlayBlend(FFrame &Stack, void *const Result)
{
    FSAnimBlend *anims = 0;
    Stack.Step(Stack.Object, &anims);
    P_GET_ROTATOR(lookDir);
    P_GET_VECTOR(moveDir);
    P_GET_FLOAT(minForwardRatio);
    P_GET_FLOAT(TweenTime);
    P_GET_UBOOL_OPTX(noloop, 0);
    P_FINISH;

    PlayBlend(*anims, lookDir, moveDir, minForwardRatio, TweenTime, noloop);
}

// AEPawn::execPlayMove (0x288660) -- script native 1543.
void AEPawn::execPlayMove(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FSAnimBlend, anims);
    P_GET_ROTATOR(lookDir);
    P_GET_VECTOR(moveDir);
    P_GET_FLOAT(TweenTime);
    P_GET_UBOOL(FBNeg);
    P_GET_UBOOL(LRNeg);
    P_GET_UBOOL(FFNeg);
    P_FINISH;

    PlayMove(anims, lookDir, moveDir, TweenTime, FBNeg, LRNeg, FFNeg, 1.0f);
}

// AEPawn::execResetToIdlePose (0x2887c0) -- script native 1701.
void AEPawn::execResetToIdlePose(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(in_framepct);
    P_GET_FLOAT_OPTX(in_tween, 0.2f);
    P_GET_UBOOL(in_snapExtraChannel);
    P_FINISH;

    ResetToIdlePose(in_framepct, in_tween, in_snapExtraChannel);
}

// AEPawn::execForceRelax (0x288db0) -- script native 1702.
void AEPawn::execForceRelax(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(inalpha);
    P_GET_FLOAT(InTime);
    P_FINISH;

    ForceRelax(inalpha, InTime);
}

// AEPawn::execGetPelvinSpineOrigin (0x28a9f0) -- script native 1377.
void AEPawn::execGetPelvinSpineOrigin(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR_REF(pelvis);
    P_GET_VECTOR_REF(spine);
    P_FINISH;

    GetPelvinSpineOrigin(*pelvis, *spine);
}

// AEPawn::execAttenuateEffect (0x28abe0) -- script native 1008.
void AEPawn::execAttenuateEffect(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(attChances);
    P_GET_INT(nbSfxToAttenuate);
    P_FINISH;

    AttenuateEffect(attChances, nbSfxToAttenuate);
}

// AEPawn::execPlayWait (0x28b120) -- script native 1544.
void AEPawn::execPlayWait(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(turnSpeed);
    P_GET_FLOAT(waitTween);
    P_GET_UBOOL(in_snapanims);
    P_FINISH;

    PlayWait(turnSpeed, waitTween, in_snapanims);
}

// AEPawn::ToggleLight -- switches the pawn's flashlight. The method has no copy of its own in retail.
inline void AEPawn::ToggleLight(UBOOL bOn)
{
    if (bOn)
        ShowFlashlight(bOn);
    if (Flashlight)
        Flashlight->ToggleLight(bOn);
}

// AEPawn::execToggleLight (0x28b2c0) -- script native 1010.
void AEPawn::execToggleLight(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bOn);
    P_FINISH;

    ToggleLight(bOn);
}

// AEPawn::execPlayAnimOnly (0x28c060) -- script native 1531.
void AEPawn::execPlayAnimOnly(FFrame &Stack, void *const Result)
{
    P_GET_NAME(Sequence);
    P_GET_FLOAT_OPTX(Rate, 1.0f);
    P_GET_FLOAT(TweenTime);
    P_GET_UBOOL(bBackward);
    P_GET_UBOOL(bContinueAtFrame);
    P_GET_UBOOL(bNoResetAction);
    P_GET_UBOOL(bNoFade);
    P_FINISH;

    PlayAnimOnly(Sequence, Rate, TweenTime, bBackward, bContinueAtFrame, bNoResetAction, bNoFade);
}

// AEPawn::execBlendAnimOverCurrent (0x28c1a0) -- script native 1538.
void AEPawn::execBlendAnimOverCurrent(FFrame &Stack, void *const Result)
{
    P_GET_NAME(Sequence);
    P_GET_FLOAT_OPTX(BlendStrength, 0.5f);
    P_GET_NAME(BoneName);
    P_GET_FLOAT_OPTX(Rate, 1.0f);
    P_GET_FLOAT(TweenTime);
    P_GET_INT_OPTX(Channel, 7);
    P_GET_UBOOL(bBackward);
    P_GET_FLOAT_OPTX(BlendTime, 0.1f);
    P_GET_UBOOL(in_loop);
    P_GET_FLOAT_OPTX(in_pauseatframe, -1.0f);
    P_FINISH;

    BlendAnimOverCurrent(Sequence, BlendStrength, BoneName, Rate, TweenTime, Channel, bBackward, BlendTime, in_loop, in_pauseatframe);
}
