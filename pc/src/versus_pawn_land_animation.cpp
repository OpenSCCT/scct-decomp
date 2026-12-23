// versus_pawn_land_animation.cpp -- the animation an SBasePawn lands with
#include "versus_pawn_action_layout.h"
#include "versus_pawn_actions.h"

// ASBasePawn::PlayLandAnimation: the sequence of a landing action. A pawn that lands knocked out
// lets the root motion of its fall move it on.
void ASBasePawn::PlayLandAnimation(INT Action)
{
    FName Sequence = NAME_None;
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    Instance->GetActiveAnimSequence(0);
    FLOAT TweenTime = 0.f;
    switch (Action) {
    case SA_LAND_DROPATTACK:
        TweenTime = 0.f;
        Instance->ApplyBlendParams(19, 1.f, 0.f, 0.f, NAME_None, 0);
        if (!WeaponLoaded)
            PlayAnim(19, NAME_LandStAkKA0, 1.f, 0.f);
        else
            PlayAnim(19, NAME_LandStAkKA2, 1.f, 0.f);
        break;
    case SA_LAND_INERTE:
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        TweenTime = .083333f;
        Sequence = NAME_LandStXxBk2;
        break;
    case SA_WALK_ST_LAND_OH:
        PlayAnim(1, NAME_JoggStRpFd0, 1.f, 0.f);
        Instance->ApplyBlendParams(1, 1.f, 0.f, 0.f, NAME_None, 0);
        break;
    case SA_DROPATTACK_LAND:
        TweenTime = 0.f;
        Sequence = WeaponLoaded ? NAME_LandStAkDA2 : NAME_LandStAkDA0;
        break;
    case SA_LAND_CR_0H_QUIET:
        Sequence = ALandQuiet;
        TweenTime = .083333f;
        break;
    case SA_LAND_CR_2H_QUIET:
        Sequence = ALandQuiet2H;
        TweenTime = .083333f;
        break;
    case SA_LAND_ST_0H_LOW:
        Sequence = ALandLow;
        TweenTime = .083333f;
        break;
    case SA_LAND_ST_2H_LOW:
        Sequence = ALandLow2H;
        TweenTime = .083333f;
        break;
    case SA_LAND_ST_0H_HIGH:
        TweenTime = .05f;
        if (bIsCrouched && SPawnType == SPAWNOFFENSE)
            Sequence = NAME_landCrAlHi0;
        else
            Sequence = ALandHi;
        break;
    case SA_LAND_ST_2H_HIGH:
        Sequence = ALandHi2H;
        TweenTime = .05f;
        break;
    }
    if (Action != SA_LAND_INERTE)
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
    if (Sequence != NAME_None)
        PlayAnim(0, Sequence, 1.f, TweenTime);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PlayLandAnimation(ASBasePawn *A, ASBasePawn *B, INT Action)
{
    Escape((void *)&GMath_Zero);
    Escape((void *)&GMath_UnitZ);
    A->PlayLandAnimation(Action);
    B->PlayLandAnimation(Action);
    A->PlayLandAnimation(Action);
}
