// sbase_pawn_wake_animation.cpp -- the animation that puts a fallen SBasePawn back on its feet
#include "sbase_pawn_moves.h"
#include "../../mesh/mesh_instance_types.h"
#include "../../mesh/skeletal_animation_types.h"

// Lets the animation's root motion move the pawn, on top of additional physics.
__forceinline void ASBasePawn::StartWakeRootMotion()
{
    iLockRootMotionType = 1;
    setPhysics(PHYS_None, 0, GMath_UnitZ);
    setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
    bUseRootMotionAdditionnalPhysics = 1;
    RootMotionAdditionnalPhysics = 1;
    vMoveAfterRM = GMath_Zero;
    rRotAfterRM = 0;
}

// ASBasePawn::PlayWakeAnimation: the sequence that matches the one the pawn fell with.
void ASBasePawn::PlayWakeAnimation()
{
    FName Current = NAME_None;
    FName Sequence;

    if (Mesh) {
        Mesh->MeshGetInstance(this);
        Current = MeshInstance->GetActiveAnimSequence(0);
    }

    if (SPawnType == SPAWNDEFENSE) {
        if (Current == ADeathCrForward) {
            Sequence = AWakeCrForward;
        } else if (Current == ADeathCrLeft) {
            Sequence = AWakeCrLeft;
        } else if (Current == ADeathCrRight) {
            Sequence = AWakeCrRight;
        } else if (Current == ADeathCrDown) {
            Sequence = AWakeCrDown;
        } else if (Current == NAME_XxxxCrAlAk0) {
            Sequence = NAME_WakeCrSpFd0;
        } else if (Current == ADeathCrBack || (Current == NAME_StrkCrAlBk0 && StrkType == 0)) {
            StartWakeRootMotion();
            Sequence = AWakeCrBack;
        } else if (Current == ADeathStForward) {
            Sequence = AWakeStForward;
        } else if (Current == ADeathStBack || (Current == NAME_StrkCrAlBk0 && StrkType == 1)
                   || Current == NAME_GrabStMmEd1) {
            StartWakeRootMotion();
            Sequence = AWakeStBack;
        } else if (Current == ADeathStLeft) {
            Sequence = AWakeStLeft;
        } else if (Current == ADeathStRight) {
            Sequence = AWakeStRight;
        } else if (Current == ADeathStDown) {
            Sequence = AWakeStDown;
        } else if (Current == ADeathCrForward2H) {
            Sequence = AWakeCrForward2H;
        } else if (Current == ADeathCrBack2H || (Current == NAME_StrkCrAlBk0 && StrkType == 2)) {
            StartWakeRootMotion();
            Sequence = AWakeCrBack2H;
        } else if (Current == ADeathCrLeft2H) {
            Sequence = AWakeCrLeft2H;
        } else if (Current == ADeathCrRight2H) {
            Sequence = AWakeCrRight2H;
        } else if (Current == ADeathCrDown2H) {
            Sequence = AWakeCrDown2H;
        } else if (Current == ADeathStForward2H) {
            Sequence = AWakeStForward2H;
        } else if (Current == ADeathStBack2H || (Current == NAME_StrkCrAlBk0 && StrkType == 3)) {
            StartWakeRootMotion();
            Sequence = AWakeStBack2H;
        } else if (Current == ADeathStLeft2H) {
            Sequence = AWakeStLeft2H;
        } else if (Current == ADeathStRight2H) {
            Sequence = AWakeStRight2H;
        } else if (Current == ADeathStDown2H) {
            Sequence = AWakeStDown2H;
        } else if (Current == NAME_GrbdStAlXxa || Current == NAME_GrbdStAlXxb
                   || Current == NAME_GrbdStAlKo0) {
            Sequence = NAME_GrbdStAlWkA;
        } else if (Current == NAME_XxxxStAlAk0) {
            Sequence = NAME_WakeStSpFd0;
        } else if (Current == NAME_XxxxStAlAk2) {
            Sequence = NAME_WakeStSpFd2;
        } else if (Current == NAME_XxxxCrAlAk2) {
            Sequence = NAME_WakeCrSpFd2;
        } else if (Current == NAME_XxxxDnAlBk0) {
            if (bIsCrouched)
                Sequence = AWakeCrBack2H;
            else
                Sequence = AWakeStBack2H;
        } else if (Current == NAME_LandStXxBk2) {
            Sequence = NAME_WakeStSpBk2;
            StartWakeRootMotion();
        } else {
            return;
        }
    } else {
        StartWakeRootMotion();
        if (bIsCrouched) {
            if (!WeaponLoaded)
                Sequence = AWakeCrBack;
            else
                Sequence = AWakeCrBack2H;
        } else {
            if (!WeaponLoaded)
                Sequence = AWakeStBack;
            else
                Sequence = AWakeStBack2H;
        }
    }

    if (Sequence != NAME_None) {
        PlayAnim(0, Sequence, 1.f, 0.f);
        Mesh->MeshGetInstance(this);
        void *Anim = MeshInstance->GetAnimNamed(Sequence);
        if (Mesh->MeshGetInstance(this)->GetAnimCount()
            && Mesh->MeshGetInstance(this)->AnimGetRate(Anim) > 0.f)
            iLastWakeTime = Mesh->MeshGetInstance(this)->AnimGetFrameCount(Anim)
                / Mesh->MeshGetInstance(this)->AnimGetRate(Anim) + Level->TimeSeconds;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PlayWakeAnimation(ASBasePawn *A, ASBasePawn *B)
{
    Escape((void *)&GMath_UnitZ);
    Escape((void *)&GMath_Zero);
    A->PlayWakeAnimation();
    B->PlayWakeAnimation();
}
