// pawn_execute_action.cpp -- ASBasePawn::ExecuteAction

#include "pawn_action_layout.h"
#include "pawn_actions.h"
#include "../../core/mem_mark.h"

// ASBasePawn::ExecuteAction -- starts one of the actions of a pawn: sets its movement mode, the
// way its root motion is to end, its collision and its animations.
void ASBasePawn::ExecuteAction(INT Action)
{
    BYTE PreviousBTW = BTW;
    FVector X;
    FVector Y;
    FVector Z;
    {
        FCoords Coords = GMath.UnitCoords / Rotation;
        X = Coords.XAxis;
        Y = Coords.YAxis;
    }
    X.Z = 0.f;
    Y.Z = 0.f;
    Z = GMath_UnitZ;
    BlendChangeTime = .25f;
    fBlendTimeWithC0 = 0.f;
    USkeletalMesh *SkeletalMesh = Cast<USkeletalMesh>(Mesh);
    if (!SkeletalMesh)
        return;
    SkeletalMesh->UMesh::MeshGetInstance(this);
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    switch (Action) {
    case SA_CAMNETWORK_BG:
        bUsingCamNetwork = 1;
        break;
    case SA_CAMNETWORK_END:
        bUsingCamNetwork = 0;
        break;
    case SA_NONE:
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        SetCollision(0, 0, 0);
        break;
    case SA_EXIT_REPOS:
        bNoReposAtEnd = 1;
        break;
    case SA_FALL_DEAD:
        PlayAnim(0, NAME_FallStAlFr0, 1.f, 0.f, 1);
        break;
    case SA_DROPMINE_UNGRAB:
        Instance->ApplyBlendParams(24, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (bIsCrouched) {
            PlayAnim(24, NAME_MineCrAlBg0, 1.f, 0.f, 0, 1);
        } else {
            PlayAnim(24, NAME_MineStAlBg0, 1.f, 0.f, 0, 1);
        }
        break;
    case SA_DROPMINE_GRAB:
        Instance->ApplyBlendParams(24, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (bIsCrouched) {
            PlayAnim(24, NAME_MineCrAlBg0, 1.f, 0.f);
        } else {
            PlayAnim(24, NAME_MineStAlBg0, 1.f, 0.f);
        }
        break;
    case SA_DROPMINE:
        Instance->ApplyBlendParams(24, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (bIsCrouched) {
            PlayAnim(24, NAME_MineCrAlEd0, 1.f, 0.f);
        } else {
            PlayAnim(24, NAME_MineStAlEd0, 1.f, 0.f);
        }
        break;
    case SA_HANDINTERACT:
        Instance->ApplyBlendParams(24, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (!WeaponLoaded) {
            PlayAnim(24, NAME_ButtStAIFd0, 1.f, 0.f);
        } else {
            PlayAnim(24, NAME_ButtStAIFd2, 1.f, 0.f);
        }
        break;
    case SA_HANDINTERACT_BACK:
        bActionsSendByServerMove = 1;
        Instance->ApplyBlendParams(24, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (!WeaponLoaded) {
            PlayAnim(24, NAME_ButtStAIFd0, 1.f, 0.f, 0, 1);
        } else {
            PlayAnim(24, NAME_ButtStAIFd2, 1.f, 0.f, 0, 1);
        }
        break;
    case SA_REANIMATE:
        Instance->ApplyBlendParams(16, 1.f, 0.f, 0.f, NAME_None, 0);
        if (WeaponLoaded == 2) {
            if (bIsCrouched) {
                PlayAnim(16, NAME_ReanCrAlFd2, 1.f, 0.f);
            } else {
                PlayAnim(16, NAME_ReanStAlFd2, 1.f, 0.f);
            }
        } else {
            if (bIsCrouched) {
                PlayAnim(16, NAME_ReanCrAlFd0, 1.f, 0.f);
            } else {
                PlayAnim(16, NAME_ReanStAlFd0, 1.f, 0.f);
            }
        }
        break;
    case SA_COUGHT_START:
        Instance->ApplyBlendParams(20, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(20, NAME_CaughStSpFd2, 1.f, 0.f, 1);
        break;
    case SA_COUGHT_STOP:
        Instance->BlendToAlpha(20, 0.f, .2f);
        break;
    case SA_BINOCULAR_USING:
        PlayAnim(22, NAME_WaitSpSpMix, 1.f, 0.f, 1);
        Instance->ApplyBlendParams(22, 0.f, 0.f, 0.f, NAME_B_Spine1, 0);
        Instance->BlendToAlpha(22, 1.f, .2f);
        break;
    case SA_BINOCULAR_END_USING:
        Instance->BlendToAlpha(22, 0.f, .2f);
        break;
    case SA_NO_IK:
        IK_Type = IKT_NONE;
        break;
    case SA_PALM_DESACTIVATE:
        IK_Type = IK_Type_Previous;
        Instance->BlendToAlpha(22, 0.f, .4f);
        break;
    case SA_PALM_USING:
        IK_Type = IKT_NONE;
        Instance->ApplyBlendParams(22, .1f, 0.f, 0.f, NAME_B_Spine1, 0);
        Instance->BlendToAlpha(22, 1.f, .2f);
        if (!IsChannelAnimating(22)) {
            if (!WeaponLoaded) {
                if (bIsCrouched) {
                    PlayAnim(22, NAME_PalmCrAlNt0, .5f, 0.f, 1);
                } else {
                    PlayAnim(22, NAME_PalmStAlNt0, .5f, 0.f, 1);
                }
            } else {
                if (bIsCrouched) {
                    PlayAnim(22, NAME_PalmCrAlNt2, .5f, 0.f, 1);
                } else {
                    PlayAnim(22, NAME_PalmStAlNt2, .5f, 0.f, 1);
                }
            }
        }
        break;
    case SA_FIRE:
        Instance->ApplyBlendParams(21, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        PlayAnim(21, NAME_ReloStSpFd3, 1.f, 0.f);
        break;
    case SA_FIRE_GRENADE:
        Instance->ApplyBlendParams(21, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        PlayAnim(21, NAME_ReloStSpFd1, 1.f, 0.f);
        break;
    case SA_RELOAD:
    case SA_RELOAD_1:
    case SA_RELOAD_2:
    case SA_RELOAD_3:
    case SA_RELOAD_4:
    case SA_RELOAD_5:
        iNbAmmoToReload = 6;
        switch (Action) {
        case SA_RELOAD:
            iNbAmmoToReload = 6;
            break;
        case SA_RELOAD_1:
            iNbAmmoToReload = 1;
            break;
        case SA_RELOAD_2:
            iNbAmmoToReload = 2;
            break;
        case SA_RELOAD_3:
            iNbAmmoToReload = 3;
            break;
        case SA_RELOAD_4:
            iNbAmmoToReload = 4;
            break;
        case SA_RELOAD_5:
            iNbAmmoToReload = 5;
            break;
        }
        IK_Type = IKT_NONE;
        Instance->ApplyBlendParams(21, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (MyWeapon) {
            if (MyWeapon->IsKindOfClass(ASWeaponDefense_Shotgun::StaticClass())) {
                PlayAnim(21, NAME_ReloStSpFd2S, 1.f, 0.f);
            } else {
                if (MyWeapon->IsKindOfClass(ASWeaponDefense_Uzi::StaticClass())) {
                    PlayAnim(21, NAME_ReloStSpFd2SU, 1.f, 0.f);
                } else {
                    PlayAnim(21, NAME_ReloStSpFd2, 1.f, 0.f);
                }
            }
        } else {
            if (((ASPAWNDEFENSE *)this)->WeaponDummy) {
                if (((ASPAWNDEFENSE *)this)->WeaponDummy->IsKindOfClass(
                        ASWeaponDefenseDummy_Shotgun::StaticClass())) {
                    PlayAnim(21, NAME_ReloStSpFd2S, 1.f, 0.f);
                } else {
                    if (((ASPAWNDEFENSE *)this)->WeaponDummy->IsKindOfClass(
                            ASWeaponDefenseDummy_Uzi::StaticClass())) {
                        PlayAnim(21, NAME_ReloStSpFd2SU, 1.f, 0.f);
                    } else {
                        PlayAnim(21, NAME_ReloStSpFd2, 1.f, 0.f);
                    }
                }
            } else {
                PlayAnim(21, NAME_ReloStSpFd2, 1.f, 0.f);
            }
        }
        break;
    case SA_LAND_AFTER_BLAST_WALL:
        bWeaponTransit = 1;
        if (SPawnType == SPAWNDEFENSE) {
            eventEvSetWeaponLoaded(0);
        }
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LandStXxFd2, 1.f, 0.f);
        break;
    case SA_WAKE_AFTER_BLAST_WALL:
        iLockRootMotionType = 1;
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        bWeaponTransit = 1;
        if (SPawnType == SPAWNDEFENSE) {
            PlayAnim(0, NAME_WakeStSpFd2, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_WakeStSpDn0, 1.f, 0.f);
        }
        break;
    case SA_QUICK_THROW:
        bQuickGadgetHasBegun = 1;
        PlayAnim(22, NAME_ThroStAlMix, 1.f, 0.f);
        Instance->ApplyBlendParams(22, 0.f, 0.f, 0.f, NAME_B_Spine1, 0);
        Instance->BlendToAlpha(22, 1.f, .1f);
        break;
    case SA_DROPATTACK_LAND:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (!WeaponLoaded) {
            PlayAnim(0, NAME_LandStAkDA0, 1.f, 0.f);
            m_AttackTarget = 0;
        } else {
            PlayAnim(0, NAME_LandStAkDA2, 1.f, 0.f);
            m_AttackTarget = 0;
        }
        break;
    case SA_ELBOW_ATTACK_MISSED:
        Instance->ApplyBlendParams(19, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (!WeaponLoaded) {
            PlayAnim(19, NAME_AtakStAlFd0, 1.5f, 0.f);
        } else {
            PlayAnim(19, NAME_AtakStAlFd2, 1.f, 0.f);
        }
        break;
    case SA_ELBOW_ATTACKED_GOBACK:
        IK_Type = IKT_NONE;
        Acceleration = GMath_Zero;
        iLockRootMotionType = 5;
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        if (m_AttackedBy) {
            Z = m_AttackedBy->Location - Location;
            Z.Z = 0.f;
            FCheckResult Hit(1.f);
            GetLevel()->MoveActor(this, GMath_Zero, Z.Rotation(), Hit);
            ReceivedRotation = Rotation;
        }
        m_AttackedBy = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        if (bIsCrouched) {
            PlayAnim(0, NAME_StrkCrAlBk2, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_StrkStAlBk2, 1.f, 0.f);
        }
        break;
    case SA_REMOVE_COLLISION:
        m_AttackedBy = 0;
        m_AttackTarget = 0;
        bCanBeTerminated = 1;
        bLyingOnGround = 1;
        if (Health > 0) {
            bSleeping = 1;
        }
        SetCollision(1, 0, 0);
        break;
    case SA_CHARGE_ATTACKED_GOBACK:
        IK_Type = IKT_NONE;
        Acceleration = GMath_Zero;
        iLockRootMotionType = 7;
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        if (bIsRolling) {
            Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
            bIsRolling = 0;
        }
        if (Controller) {
            if (Controller->RemoteRole != ROLE_AutonomousProxy) {
                if (m_AttackedBy) {
                    Z = m_AttackedBy->Location - Location;
                    Z.Z = 0.f;
                    FCheckResult Hit(1.f);
                    GetLevel()->MoveActor(this, GMath_Zero, Z.Rotation(), Hit);
                    SpecialYaw = Rotation.Yaw;
                }
            } else {
                FCheckResult Hit(1.f);
                FRotator NewRotation = Rotation;
                NewRotation.Yaw = SpecialYaw;
                GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit);
            }
        } else {
            FCheckResult Hit(1.f);
            FRotator NewRotation = Rotation;
            NewRotation.Yaw = SpecialYaw;
            GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit);
        }
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        PlayAnim(0, NAME_StrkCrAlBk0, 1.f, .05f);
        if (!WeaponLoaded) {
            if (bIsCrouched) {
                StrkType = STRK_CR0;
            } else {
                StrkType = STRK_ST0;
            }
        } else {
            if (bIsCrouched) {
                StrkType = STRK_CR2;
            } else {
                StrkType = STRK_ST2;
            }
        }
        break;
    case SA_STANDUP:
        bStillGrabbed = 0;
        m_AttackedBy = 0;
        m_AttackTarget = 0;
        bCanBeTerminated = 0;
        bSleeping = 0;
        SetCollision(1, 1, 1);
        bCollideWorld = 1;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayWakeAnimation();
        break;
    case SA_ELBOW_ATTACK_GROUND:
        Instance->ApplyBlendParams(19, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(19, NAME_AtakStAlDn0, 1.5f, 0.f);
        break;
    case SA_ELBOW_ATTACK:
        Instance->ApplyBlendParams(19, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (!WeaponLoaded) {
            PlayAnim(19, NAME_AtakStAlFd0, 1.5f, 0.f);
        } else {
            PlayAnim(19, NAME_AtakStAlFd2, 1.f, 0.f);
        }
        break;
    case SA_GRAB_AVOIDED:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayWalkingAction(SA_WALK_ST_0H);
        break;
    case SA_GRABBED_AVOID:
        SetCollision(1, 1, 1);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bActionsSendByServerMove = 0;
        PlayWalkingAction(SA_WALK_ST_2H);
        Instance->BlendToAlpha(22, 0.f, .2f);
        bCollideWorld = 1;
        break;
    case SA_GRABBED_RELEASE_KO:
        bStillGrabbed = 1;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bActionsSendByServerMove = 0;
        m_AttackedBy = 0;
        SetCollision(1, 0, 0);
        bCollideWorld = 1;
        bSleeping = 1;
        PlayAnim(0, NAME_GrbdStAlKo0, 1.f, 0.f);
        break;
    case SA_GRABBED_RELEASE:
        bStillGrabbed = 1;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bActionsSendByServerMove = 0;
        m_AttackedBy = 0;
        bCollideWorld = 1;
        PlayAnim(0, NAME_GrbdStAlXxa, 1.f, 0.f);
        break;
    case SA_GRABBED_RELEASE_DROPTECH:
        bStillGrabbed = 1;
        if (Physics == PHYS_RootMotion) {
            setPhysics(PHYS_None, 0, GMath_UnitZ);
        }
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        iLockRootMotionType = 3;
        bUseRootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        m_AttackedBy = 0;
        SetCollision(1, 0, 0);
        PlayAnim(0, NAME_GrbdStAlXxb, 1.f, 0.f);
        break;
    case SA_GRABBED_RELEASE_DMG:
        bStillGrabbed = 1;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bActionsSendByServerMove = 0;
        m_AttackedBy = 0;
        SetCollision(1, 0, 0);
        bCollideWorld = 1;
        PlayAnim(0, NAME_GrbdStAlXxa, 1.f, 0.f);
        break;
    case SA_GRABBED_RELEASE_STRANGLE:
        bStillGrabbed = 1;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bActionsSendByServerMove = 0;
        m_AttackedBy = 0;
        SetCollision(1, 0, 0);
        bCollideWorld = 1;
        PlayAnim(0, NAME_GrbdStAlXxa, 1.f, 0.f);
        break;
    case SA_GRAB_RELEASE_GRABBED_LD:
        m_AttackTarget = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        PlayAnim(0, NAME_GrabStAlxxa, 4.f, 0.f);
        break;
    case SA_GRABBED_RELEASE_GRABBING_LD:
        bStillGrabbed = 1;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        m_AttackedBy = 0;
        SetCollision(1, 1, 1);
        bCollideWorld = 1;
        bActionsSendByServerMove = 0;
        PlayAnim(0, NAME_GrbdStAlEd0, 1.f, 0.f);
        break;
    case SA_GRAB_RELEASE_KO:
        if (m_PawnNoMoreGrabbed) {
            m_PawnNoMoreGrabbed->ExecuteAction(SA_GRABBED_RELEASE_KO);
        }
        m_AttackTarget = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        PlayAnim(0, NAME_GrabStAlKo0, 1.f, 0.f);
        break;
    case SA_GRAB_RELEASE:
        if (m_PawnNoMoreGrabbed) {
            m_PawnNoMoreGrabbed->ExecuteAction(SA_GRABBED_RELEASE_KO);
        }
        m_AttackTarget = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        PlayAnim(0, NAME_GrabStAlXxb, 1.f, 0.f);
        break;
    case SA_GRAB_RELEASE_BOTH_DIE:
        if (m_PawnNoMoreGrabbed) {
            m_PawnNoMoreGrabbed->ExecuteAction(SA_GRABBED_RELEASE_DMG);
        }
        m_AttackTarget = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        PlayAnim(0, NAME_GrabStAlXxC, 1.f, 0.f);
        break;
    case SA_GRAB_RELEASE_DMG:
        if (m_PawnNoMoreGrabbed) {
            m_PawnNoMoreGrabbed->StandUp();
        }
        m_AttackTarget = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        PlayAnim(0, NAME_GrabStAlXxC, 1.f, 0.f);
        break;
    case SA_GRAB_RELEASE_STRANGLE:
        if (m_PawnNoMoreGrabbed) {
            m_PawnNoMoreGrabbed->ExecuteAction(SA_GRABBED_RELEASE_STRANGLE);
        }
        m_AttackTarget = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        PlayAnim(0, NAME_GrabStAlxxa, 1.f, 0.f);
        break;
    case SA_GRAB_RELEASE_GRABBED_DMGED:
        if (m_PawnNoMoreGrabbed) {
            m_PawnNoMoreGrabbed->ExecuteAction(SA_GRABBED_RELEASE_DMG);
        }
        m_AttackTarget = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        PlayAnim(0, NAME_GrabStAlxxa, 1.f, 0.f);
        break;
    case SA_GRABBED_CATCH:
        IK_Type = IKT_NONE;
        setPhysics(PHYS_FollowParent, 0, GMath_UnitZ);
        bActionsSendByServerMove = 0;
        SetCollision(1, 0, 0);
        bCollideWorld = 0;
        Instance->ApplyBlendParams(24, 0.f, 0.f, 0.f, NAME_B_Spine1, 0);
        Instance->BlendToAlpha(22, 0.f, .2f);
        PlayAnim(0, NAME_GrbdStAlBg0, 1.f, 0.f);
        break;
    case SA_GRAB_DROPATTACKED:
        if (m_PawnNoMoreGrabbed) {
            m_PawnNoMoreGrabbed->ExecuteAction(SA_GRABBED_RELEASE_DROPTECH);
        }
        m_AttackTarget = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        SetCollision(0, 0, 0);
        if (Physics == PHYS_RootMotion) {
            setPhysics(PHYS_None, 0, GMath_UnitZ);
        }
        if (SPawnType == SPAWNOFFENSE) {
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            iLockRootMotionType = 3;
            RootMotionAdditionnalPhysics = 0;
            bUseRootMotionAdditionnalPhysics = 1;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
        }
        PlayDeathAnimation(DIE_Backward);
        break;
    case SA_GRAB_CATCH:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        m_PawnNoMoreGrabbed = m_AttackTarget;
        if (m_AttackTarget) {
            m_AttackTarget->ExecuteAction(SA_GRABBED_CATCH);
        }
        bCanWalkOffLedges = 0;
        bAvoidLedges = 1;
        bStopAtLedges = 1;
        IK_Type = IKT_NONE;
        PlayAnim(0, NAME_GrabStAlBg0, 1.f, 0.f);
        break;
    case SA_GRABBED:
        if (m_AttackedBy) {
            IK_Type = IKT_NONE;
            PlayWalkingAction(SA_GRABBED);
            setPhysics(PHYS_FollowParent, 0, GMath_UnitZ);
        }
        break;
    case SA_GRAB:
        IK_Type = IKT_NONE;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (m_AttackTarget) {
            m_AttackTarget->m_AttackedBy = this;
            m_AttackTarget->ExecuteAction(SA_GRABBED);
        }
        PlayWalkingAction(SA_GRAB);
        break;
    case SA_VISION_EMF:
    case SA_VISION_NIGHT:
    case SA_VISION_THERMAL:
    case SA_VISION_MOTION:
    case SA_GOG_SWITCH_WITHOUTANIM:
    case SA_GOG_DYNNOANIM:
        eventExecuteActionForGoggle(Action);
        break;
    case SA_GOG_HEADMVT_OFF:
        eventExecuteActionForGoggle(72);
        if (WeaponLoaded && SPawnType == SPAWNOFFENSE) {
            PlayAnim(18, NAME_GoglStSpDn2, 1.f, 0.f);
        } else {
            PlayAnim(18, NAME_GoglStAlDn2, 1.f, 0.f);
        }
        Instance->ApplyBlendParams(18, 0.f, 0.f, 0.f, NAME_B_Head, 0);
        Instance->BlendToAlpha(18, 1.f, .3f);
        break;
    case SA_GOG_HEADMVT_ON:
        if (WeaponLoaded && SPawnType == SPAWNOFFENSE) {
            PlayAnim(18, NAME_GoglStSpDn2, 1.f, 0.f);
        } else {
            PlayAnim(18, NAME_GoglStAlDn2, 1.f, 0.f);
        }
        Instance->ApplyBlendParams(18, 0.f, 0.f, 0.f, NAME_B_Head, 0);
        Instance->BlendToAlpha(18, 1.f, .3f);
        break;
    case SA_JAMMER_START:
        eventevStickyShockSfx(1);
        break;
    case SA_JAMMER_STOP:
        eventevStickyShockSfx(0);
        break;
    case SA_DMG_ELECTRIC:
    case SA_DMG_ELECTRIC_NOANIMS:
        eventBeginStickySkin();
        bStickyShocking = 1;
        eventevStickyShockSfx(1);
        // Falls through.
    case SA_DMG_SPECIAL_LEFT:
    case SA_DMG_SPECIAL_RIGHT:
    case SA_DMG_SPECIAL_FRONT:
    case SA_DMG_SPECIAL_BACK:
    case SA_DMG_HEAD:
    case SA_DMG_CHEST_BACK:
    case SA_DMG_CHEST_FRONT:
    case SA_DMG_CHEST_LEFT:
    case SA_DMG_CHEST_RIGHT:
    case SA_DMG_ARM_LEFT:
    case SA_DMG_ARM_RIGHT:
    case SA_DMG_LEG_LEFT:
    case SA_DMG_LEG_RIGHT:
        if (IK_TypeBeforeDamage == IKT_NONE) {
            IK_TypeBeforeDamage = IK_Type;
        }
        IK_Type = IKT_NONE;
        PlayDamageAnimation(Action);
        break;
    case SA_DMG_ELECTRIC_STOP:
        if (IK_Type == IKT_NONE) {
            IK_Type = IK_TypeBeforeDamage;
        }
        IK_TypeBeforeDamage = IKT_NONE;
        bStickyShocking = 0;
        eventRestoreSkins();
        eventevStickyShockSfx(0);
        Instance->BlendToAlpha(23, 0.f, .2f);
        break;
    case SA_DMG_ELECTRIC_STOP_ANIM:
        if (IK_Type == IKT_NONE) {
            IK_Type = IK_TypeBeforeDamage;
        }
        IK_TypeBeforeDamage = IKT_NONE;
        Instance->BlendToAlpha(23, 0.f, .2f);
        break;
    case SA_DIE_FORWARD:
        m_AttackedBy = 0;
        bSleeping = 1;
        SetCollision(1, 0, 0);
        if (Physics == PHYS_RootMotion) {
            setPhysics(PHYS_None, 0, GMath_UnitZ);
        }
        if (SPawnType == SPAWNOFFENSE) {
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            iLockRootMotionType = 3;
            RootMotionAdditionnalPhysics = 1;
            bUseRootMotionAdditionnalPhysics = 1;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
        } else {
            setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        }
        PlayDeathAnimation(DIE_Forward);
        break;
    case SA_DIE_BACKWARD:
        m_AttackedBy = 0;
        bSleeping = 1;
        SetCollision(1, 0, 0);
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 1;
        bUseRootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        PlayDeathAnimation(DIE_Backward);
        break;
    case SA_DIE_LEFT:
        m_AttackedBy = 0;
        bSleeping = 1;
        SetCollision(1, 0, 0);
        if (Physics == PHYS_RootMotion) {
            setPhysics(PHYS_None, 0, GMath_UnitZ);
        }
        if (SPawnType == SPAWNOFFENSE) {
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            iLockRootMotionType = 3;
            RootMotionAdditionnalPhysics = 1;
            bUseRootMotionAdditionnalPhysics = 1;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
        } else {
            setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        }
        PlayDeathAnimation(DIE_Left);
        break;
    case SA_DIE_RIGHT:
        m_AttackedBy = 0;
        bSleeping = 1;
        SetCollision(1, 0, 0);
        if (Physics == PHYS_RootMotion) {
            setPhysics(PHYS_None, 0, GMath_UnitZ);
        }
        if (SPawnType == SPAWNOFFENSE) {
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            iLockRootMotionType = 3;
            RootMotionAdditionnalPhysics = 1;
            bUseRootMotionAdditionnalPhysics = 1;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
        } else {
            setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        }
        PlayDeathAnimation(DIE_Right);
        break;
    case SA_DIE_INPLACE:
        m_AttackedBy = 0;
        bSleeping = 1;
        SetCollision(1, 0, 0);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (SPawnType == SPAWNOFFENSE) {
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            iLockRootMotionType = 3;
            RootMotionAdditionnalPhysics = 1;
            bUseRootMotionAdditionnalPhysics = 1;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
        }
        PlayDeathAnimation(DIE_InPlace);
        break;
    case SA_DIE_DROPATTACK:
        m_AttackedBy = 0;
        bSleeping = 1;
        SetCollision(1, 0, 0);
        PlayDeathAnimation(DIE_DropAttacked);
        if (Physics == PHYS_RootMotion) {
            setPhysics(PHYS_None, 0, GMath_UnitZ);
        }
        if (SPawnType == SPAWNOFFENSE) {
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            iLockRootMotionType = 3;
            RootMotionAdditionnalPhysics = 1;
            bUseRootMotionAdditionnalPhysics = 1;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
        } else {
            setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        }
        break;
    case SA_DIE_FALLING:
        m_AttackedBy = 0;
        SetCollision(1, 0, 0);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LandStXxDn2, 1.f, 0.f);
        break;
    case SA_WANTS_TO_CROUCH:
        Crouch(0);
        break;
    case SA_WALK_CR_2H:
        eventEvSetWeaponLoaded(2);
        // Falls through.
    case SA_WALK_CR_0H:
        if (Action == SA_WALK_CR_0H) {
            eventEvSetWeaponLoaded(0);
        }
        bCanWalkOffLedges = 1;
        bWeaponTransit = 0;
        ClientSmoothFlags = 7;
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_None, 0);
        Instance->SetAnimRate(14, 0.f);
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayWalkingAction(Action);
        if (bIsRolling) {
            bIsRolling = 0;
            ResetWalkingChannels();
        }
        break;
    case SA_WALK_ST_0H_AFTERFL:
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_None, 0);
        Instance->SetAnimRate(14, 0.f);
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayWalkingAction(SA_WALK_ST_0H);
        Velocity = RunningSpeed * Rotation.Vector();
        ResetWalkingChannels();
        break;
    case SA_WALK_ST_2H_AFTERFL:
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_None, 0);
        Instance->SetAnimRate(14, 0.f);
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayWalkingAction(SA_WALK_ST_2H);
        break;
    case SA_WAIT_CR2ST_0H:
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayWalkingAction(SA_WAIT_CR2ST_0H);
        if (bIsRolling) {
            bIsRolling = 0;
            ResetLocomotionChannels();
        }
        PlayAnim(0, AWaitCrOut0, 1.f, 0.f);
        break;
    case SA_WAIT_CR2ST_2H:
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayWalkingAction(SA_WAIT_CR2ST_2H);
        if (bIsRolling) {
            bIsRolling = 0;
            ResetLocomotionChannels();
        }
        PlayAnim(0, AWaitCrOut2, 1.f, 0.f);
        break;
    case SA_WALK_CR_2Hto0H:
        bWeaponTransit = 1;
        PlayWalkingAction(SA_WALK_CR_2Hto0H);
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        PlayAnim(14, AUnDrawCrouch2H, 1.f, 0.f);
        break;
    case SA_WALK_CR_0Hto2H:
        bWeaponTransit = 1;
        PlayWalkingAction(SA_WALK_CR_0Hto2H);
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        PlayAnim(14, ADrawCrouch2H, 2.f, 0.f);
        break;
    case SA_WAIT_ST2CR_0H:
        PlayWalkingAction(SA_WAIT_ST2CR_0H);
        PlayAnim(0, AWaitCrIn0, 1.f, 0.f);
        break;
    case SA_WAIT_ST2CR_2H:
        PlayWalkingAction(SA_WAIT_ST2CR_2H);
        PlayAnim(0, AWaitCrIn2, 1.f, 0.f);
        break;
    case SA_WALK_ST_2H:
    case SA_RUN_ST_2H:
        bWeaponTransit = 0;
        eventEvSetWeaponLoaded(2);
        // Falls through.
    case SA_WALK_ST_0H:
        SetCollision(1, 1, 1);
        if (Action == SA_WALK_ST_0H) {
            eventEvSetWeaponLoaded(0);
        }
        bCanWalkOffLedges = 1;
        BTW = NOBTW;
        bWeaponTransit = 0;
        ClientSmoothFlags = 7;
        IK_Type = IKT_WEAPONLOADED;
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_None, 0);
        Instance->SetAnimRate(14, 0.f);
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayWalkingAction(Action);
        if (bIsRolling) {
            bIsRolling = 0;
            ResetWalkingChannels();
        }
        break;
    case SA_WALK_ST_2Hto0H:
        bWeaponTransit = 1;
        PlayWalkingAction(SA_WALK_ST_2Hto0H);
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        PlayAnim(14, AUnDrawStand2H, 1.f, 0.f);
        break;
    case SA_WALK_ST_0Hto2H:
        bWeaponTransit = 1;
        PlayWalkingAction(SA_WALK_ST_0Hto2H);
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_B_Spine1, 0);
        if (SPawnType == SPAWNOFFENSE) {
            PlayAnim(14, ADrawStand2H, 2.f, 0.f);
        }
        break;
    case SA_JUMP_ST_0H:
    case SA_JUMP_ST_2H:
        ClientSmoothFlags = 7;
        PlayJumpAnimation(Action);
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        Instance->ApplyBlendParams(1, 0.f, 0.f, 0.f, NAME_None, 0);
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        break;
    case SA_LAND_INERTE:
        SetCollision(1, 0, 0);
        // Falls through.
    case SA_LAND_DROPATTACK:
    case SA_LAND_ST_0H_HIGH:
    case SA_LAND_ST_0HTo2H_HIGH:
    case SA_LAND_ST_2H_HIGH:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        Acceleration = GMath_Zero;
        Velocity = GMath_Zero;
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        PlayLandAnimation(Action);
        break;
    case SA_LAND_CR_0H_QUIET:
    case SA_LAND_CR_2H_QUIET:
        Crouch(0);
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        PlayLandAnimation(Action);
        break;
    case SA_WALK_ST_LAND_OH:
        bNoRunAnimation = 1;
        // Falls through.
    case SA_LAND_ST_0H_LOW:
    case SA_LAND_ST_2H_LOW:
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_B_Spine1, 0);
        Instance->SetAnimRate(14, 0.f);
        PlayLandAnimation(Action);
        break;
    case SA_FALL_AFTERBARRIER:
        Velocity = 200.f * X;
        Velocity.Z -= 162.f;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        PlayAnim(0, NAME_JumpStAlBf0, 1.f, 0.f);
        break;
    case SA_FALL_AFTERLEDGEBARRIER:
        Velocity = 200.f * X;
        Velocity.Z -= 162.f;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        PlayAnim(0, AFall, 1.f, .2f);
        break;
    case SA_GRABBEDFROMLEDGE_FALL:
        Velocity = 77.5f * X;
        Velocity.Z = -681.f;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        PlayAnim(0, NAME_FallStAlFr0, 1.f, 0.f);
        break;
    case SA_FALL_INERTE:
        SetCollision(1, 0, 0);
        bBeginSpecial12Anim = 0;
        IK_Type = IKT_NONE;
        PipHFire = NOPipH;
        SetColAfterPipe4(0);
        bWeaponTransit = 0;
        if (bIsZipSpeed) {
            UnZipSpeed(0);
        }
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        if (!bIsRolling) {
            Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        }
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_B_Spine1, 0);
        Instance->SetAnimRate(14, 0.f);
        PlayAnim(0, NAME_FallStXxBk2, 1.f, .2f);
        break;
    case SA_FALL_ST_0H:
    case SA_FALL_ST_2H:
    case SA_LEDGEFALL:
    case SA_VANDAMMEFALL:
    case SA_ZIPFALL:
        bBeginSpecial12Anim = 0;
        IK_Type = IKT_WEAPONLOADED;
        PipHFire = NOPipH;
        bWeaponTransit = 0;
        if (bIsZipSpeed) {
            UnZipSpeed(0);
        }
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        if (!bIsRolling) {
            Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        }
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_B_Spine1, 0);
        Instance->SetAnimRate(14, 0.f);
        if (!WeaponLoaded) {
            PlayAnim(0, AFall, 1.f, .2f);
        } else {
            PlayAnim(0, AFall2H, 1.f, .2f);
        }
        break;
    case SA_LONG_FALL_ST_0H:
        PipHFire = NOPipH;
        bWeaponTransit = 0;
        if (bIsZipSpeed) {
            UnZipSpeed(0);
        }
        if (!vSpeedAfterRM.IsZero()) {
            Velocity = vSpeedAfterRM;
        }
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        if (!bIsRolling) {
            Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        }
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_B_Spine1, 0);
        Instance->SetAnimRate(14, 0.f);
        if (!WeaponLoaded) {
            PlayAnim(0, AFall, 1.f, .35f);
        } else {
            PlayAnim(0, AFall2H, 1.f, .35f);
        }
        break;
    case SA_DBL_JUMP_L:
        PlayAnim(0, NAME_SpltStAlLt0);
        Velocity = GMath_Zero;
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        break;
    case SA_DBL_JUMP_R:
        PlayAnim(0, NAME_SpltStAlRt0);
        Velocity = GMath_Zero;
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        break;
    case SA_DBL_JUMP_IMP:
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        MyDoJump();
        break;
    case SA_WLJP_JUMP1:
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        ChooseLeftPart();
        if (!bIsLeftPart) {
            PlayAnim(0, NAME_WljpStAlBgL, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_WljpStAlBgR, 1.f, 0.f);
        }
        break;
    case SA_WLJP_SALTO:
        iLockRootMotionType = 3;
        RootMotionAdditionnalPhysics = 0;
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        vSpeedAfterRM = -X * 370.f;
        vSpeedAfterRM.Z = -615.f;
        if (!bIsLeftPart) {
            PlayAnim(0, NAME_WljpStAlBkL, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_WljpStAlBkR, 1.f, 0.f);
        }
        break;
    case SA_WLJP_UP:
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        if (!bIsLeftPart) {
            PlayAnim(0, NAME_WljpStAlUpL, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_WljpStAlUpR, 1.f, 0.f);
        }
        break;
    case SA_WLJP_UP_WAIST:
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        if (!bIsLeftPart) {
            PlayAnim(0, NAME_WljpStAlUwL, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_WljpStAlUwL, 1.f, 0.f, 0, 0, 0, 1);
        }
        break;
    case SA_WLJP_UPSMALL:
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        if (!bIsLeftPart) {
            PlayAnim(0, NAME_WljpStAlUmL, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_WljpStAlUmL, 1.f, 0.f, 0, 0, 0, 1);
        }
        break;
    case SA_BLAST_LOOP:
        bLyingOnGround = 1;
        SetCollision(1, 0, 0);
        IK_Type = IKT_NONE;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        PlayAnim(0, NAME_BlstStAlDn2, 1.f, .1f, 1);
        break;
    case SA_BLAST_LOOP_AFTERGRAB:
        bLyingOnGround = 1;
        SetCollision(1, 0, 0);
        m_AttackTarget = 0;
        bCollideWorld = 1;
        m_AttackedBy = 0;
        bAvoidLedges = 0;
        bStopAtLedges = 0;
        bCanWalkOffLedges = 1;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        PlayAnim(0, NAME_BlstStAlDn2, 1.f, .1f, 1);
        break;
    case SA_BLAST_OBSTACLE:
        m_AttackTarget = 0;
        m_AttackedBy = 0;
        bLyingOnGround = 1;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        PlayAnim(0, NAME_BlstStAlIt2, 1.f, 0.f);
        break;
    case SA_BLAST_FLOOR:
        m_AttackTarget = 0;
        m_AttackedBy = 0;
        bLyingOnGround = 1;
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        PlayAnim(0, NAME_BlstStAlEd2, 1.f, 0.f);
        break;
    case SA_BLAST_WAKEUP:
        iLockRootMotionType = 1;
        setPhysics(PHYS_None, 0, GMath_UnitZ);
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        if (SPawnType == SPAWNOFFENSE) {
            if (bIsCrouched) {
                PlayAnim(0, AWakeCrBack, 1.f, 0.f);
            } else {
                PlayAnim(0, AWakeStBack, 1.f, 0.f);
            }
        } else {
            if (bIsCrouched) {
                PlayAnim(0, AWakeCrBack2H, 1.f, 0.f);
            } else {
                PlayAnim(0, AWakeStBack2H, 1.f, 0.f);
            }
        }
        break;
    case SA_LEDGE_GRAB:
        bBeginSpecial12Anim = 0;
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        Instance->ApplyBlendParams(7, 0.f, 0.f, 0.f, NAME_None, 0);
        Instance->ApplyBlendParams(8, 0.f, 0.f, 0.f, NAME_None, 0);
        TypeLedge = LEDGE_NORMAL;
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LedgStAlBg0, 2.f, .08f);
        break;
    case SA_ONLEDGE:
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(0, NAME_LedgStAlNt0, 1.f, 0.f, 1);
        BlendChangeTime = .15f;
        bBeginSpecial12Anim = 1;
        SetLedgeAnimations();
        break;
    case SA_TOPLEDGE:
        bBeginSpecial12Anim = 0;
        Acceleration = GMath_Zero;
        iLockRootMotionType = 3;
        if (StartActionRootMotion(SA_TOPLEDGE, 57.8f * X + 0.f * Y + 210.8f * Z, 0.f)) {
            PlayAnim(0, NAME_LedgStAlUp0, 1.f, .15f);
        }
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_TOPLEDGECROUCH:
        bBeginSpecial12Anim = 0;
        Acceleration = GMath_Zero;
        vMoveAfterRM = 75.7f * X + 0.f * Y + 206.1f * Z;
        rRotAfterRM = 0;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_LedgCrAlUp0, 1.f, .15f);
        break;
    case SA_CHANGELEDGE_IR:
        bBeginSpecial12Anim = 0;
        Acceleration = GMath_Zero;
        vMoveAfterRM = FVector(0.f, 0.f, .01f);
        rRotAfterRM = 0x4000;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_LedgStAlTiL, 1.f, .2f, 0, 0, 0, 1);
        break;
    case SA_CHANGELEDGE_IL:
        bBeginSpecial12Anim = 0;
        Acceleration = GMath_Zero;
        vMoveAfterRM = FVector(0.f, 0.f, .01f);
        rRotAfterRM = -0x4000;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_LedgStAlTiL, 1.f, .2f);
        break;
    case SA_CHANGELEDGE_OR:
        bBeginSpecial12Anim = 0;
        Acceleration = GMath_Zero;
        vMoveAfterRM = 75.f * X + 75.f * Y;
        rRotAfterRM = -0x4000;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_LedgStAlToL, 1.f, .2f, 0, 0, 0, 1);
        break;
    case SA_CHANGELEDGE_OL:
        bBeginSpecial12Anim = 0;
        Acceleration = GMath_Zero;
        vMoveAfterRM = 75.f * X - 75.f * Y;
        rRotAfterRM = 0x4000;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_LedgStAlToL, 1.f, .2f);
        break;
    case SA_FENCEGRAB:
        Acceleration = GMath_Zero;
        Velocity = GMath_Zero;
        setPhysics(PHYS_OnVerticalPlane, 0, GMath_UnitZ);
        PlayAnim(0, NAME_FencStAlIO0);
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        break;
    case SA_FENCEGRAB_JUMP:
        Acceleration = GMath_Zero;
        Velocity = GMath_Zero;
        setPhysics(PHYS_OnVerticalPlane, 0, GMath_UnitZ);
        PlayAnim(0, NAME_FencStAlBg0);
        break;
    case SA_ONFENCE:
        setPhysics(PHYS_OnVerticalPlane, 0, GMath_UnitZ);
        PlayAnim(0, NAME_FencStAlNt0, 1.f, 0.f, 1);
        SetFenceAnimations();
        break;
    case SA_TOPFENCE:
        Acceleration = GMath_Zero;
        PlayAnim(0, NAME_FencStAlCo0, 1.5f);
        rRotAfterRM = 0x8000;
        vMoveAfterRM = 75.f * X + 0.f * Y + -3.25f * Z;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_VANDAMME_LT:
        ClientSmoothFlags = 1;
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Vandamme, 0, GMath_UnitZ);
        PlayAnim(0, NAME_SpltStAlBgL, 1.f, 0.f);
        break;
    case SA_VANDAMME_RT:
        ClientSmoothFlags = 1;
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Vandamme, 0, GMath_UnitZ);
        PlayAnim(0, NAME_SpltStAlBgR, 1.f, 0.f);
        break;
    case SA_VANDAMME_NT:
        setPhysics(PHYS_Vandamme, 0, GMath_UnitZ);
        bControlArmForVandamme = 0;
        IK_Type = IKT_JCVD;
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(0, NAME_SpltStAlNt0, 1.f, 0.f, 1);
        RunAnim = NAME_SpltStAlUL0;
        ForwardAnim = NAME_SpltStAlUR0;
        LeftAnim = NAME_SpltStAlDL0;
        RightAnim = NAME_SpltStAlDR0;
        break;
    case SA_VANDAMME_2H:
        setPhysics(PHYS_Vandamme, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        PlayAnim(14, NAME_SpltStSpBg1, 1.f, 0.f);
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_None, 0);
        break;
    case SA_VANDAMME_0H:
        setPhysics(PHYS_Vandamme, 0, GMath_UnitZ);
        bControlArmForVandamme = 0;
        bWeaponTransit = 1;
        PlayAnim(14, NAME_SpltStSpBg1, 1.f, 0.f, 0, 1);
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_None, 0);
        break;
    case SA_CHARGING:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        fBlendCoeffWalkAnim = 385.f;
        ForwardAnim = NAME_AtakStAlCh2;
        break;
    case SA_BUMP_ENEMY:
        PlayAnim(0, NAME_AtakStAlFd2, 1.f, 0.f);
        break;
    case SA_BUMP_WALL:
        iLockRootMotionType = 7;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        PlayAnim(0, NAME_AtakChAlEd2, 1.f, 0.f);
        break;
    case SA_ROLLING:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayRollAnimation();
        break;
    case SA_ROLLINGUP:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayRollUpAnimation();
        break;
    case SA_ROLL_LAND:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        break;
    case SA_ZIP_GRAB:
        if (Physics == 6) {
            ClientSmoothFlags = 0;
            IK_Type = IKT_NONE;
            iLockRootMotionType = 3;
            RootMotionAdditionnalPhysics = 0;
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            bUseRootMotionAdditionnalPhysics = 0;
            vMoveAfterRM = -14.f * X + 6.f * Y + FVector(0.f, 0.f, 4.f);
            rRotAfterRM = 0x8000;
            if (bIsLeftPart) {
                PlayAnim(0, NAME_PipVSZilBhL);
            } else {
                PlayAnim(0, NAME_PipVSZilBhR);
            }
        } else {
            Velocity.Z = 0.f;
            setPhysics(PHYS_Linear, 0, GMath_UnitZ);
            PlayAnim(0, NAME_ZippStAlBg0);
        }
        break;
    case SA_ON_ZIP:
        if (OldPhysics == PHYS_RootMotion) {
            PlayAnim(0, NAME_PipHStAlNt0, 1.f, 0.f);
            PlayAnim(0, NAME_ZippStAlDn0, 1.f, 0.f, 1);
        } else {
            PlayAnim(0, NAME_ZippStAlDn0, 1.f, .2f, 1);
        }
        setPhysics(PHYS_Linear, 0, GMath_UnitZ);
        break;
    case SA_ON_ZIP_END_TRSPEED:
        setPhysics(PHYS_Linear, 0, GMath_UnitZ);
        PlayAnim(0, NAME_ZippCrAlDn0, 1.f, 0.f, 1);
        break;
    case SA_ON_ZIP_SPEED:
        setPhysics(PHYS_Linear, 0, GMath_UnitZ);
        SetZipSpeed();
        PlayAnim(0, NAME_ZippCrAlBg0, 1.f, 0.f);
        break;
    case SA_ON_ZIP_NORMAL:
        setPhysics(PHYS_Linear, 0, GMath_UnitZ);
        UnZipSpeed(0);
        PlayAnim(0, NAME_ZippCrAlEd0, 1.f, 0.f);
        break;
    case SA_ON_ZIP_SLOW2NORMAL:
        setPhysics(PHYS_Linear, 0, GMath_UnitZ);
        PlayAnim(0, NAME_ZippStAlSN0, 1.f, 0.f, 0, 1);
        break;
    case SA_ZIP_WALL:
        setPhysics(PHYS_Linear, 0, GMath_UnitZ);
        UnZipSpeed(0);
        PlayAnim(0, NAME_ZippCrAlBl0);
        break;
    case SA_ON_ZIP_SLOW:
        setPhysics(PHYS_Linear, 0, GMath_UnitZ);
        PlayAnim(0, NAME_ZippStAlSN0, 1.f, 0.f);
        break;
    case SA_ON_ZIP_END_TRSLOW:
        setPhysics(PHYS_Linear, 0, GMath_UnitZ);
        PlayAnim(0, NAME_ZippStAlSw0, 1.f, 0.f, 1);
        break;
    case SA_PIPE_GRAB:
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        setPhysics(PHYS_OnPipe, 0, GMath_UnitZ);
        PlayAnim(0, NAME_PipVStAlIOR, 1.5f);
        break;
    case SA_PIPE_GRABFALL:
        setPhysics(PHYS_OnPipe, 0, GMath_UnitZ);
        PlayAnim(0, NAME_PipVStAlBg0, 1.8f);
        break;
    case SA_ON_PIPE:
        if (GetLevel()->Engine->Audio) {
            GetLevel()->Engine->Audio->StopSound(this, SoundStopSpeedPipe);
        }
        setPhysics(PHYS_OnPipe, 0, GMath_UnitZ);
        if (bInvertNextLeftPart) {
            bIsLeftPart = 1;
        } else {
            bIsLeftPart = 0;
        }
        bInvertNextLeftPart = 0;
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        fBlendCoeffWalkAnim = 131.f;
        ForwardAnim = NAME_PipVStAlUpRL;
        if (bIsLeftPart) {
            if (OldPhysics == PHYS_RootMotion) {
                PlayAnim(0, NAME_PipVStAlNtL, 1.f, 0.f, 1);
            } else {
                PlayAnim(0, NAME_PipVStAlNtL, 1.f, .2f, 1);
            }
        } else {
            if (OldPhysics == PHYS_RootMotion) {
                PlayAnim(0, NAME_PipVStAlNtL, 1.f, 0.f, 1, 0, 0, 1);
            } else {
                PlayAnim(0, NAME_PipVStAlNtL, 1.f, .2f, 1, 0, 0, 1);
            }
        }
        Velocity = GMath_Zero;
        break;
    case SA_TOPPIPE:
        Acceleration = GMath_Zero;
        if (bIsLeftPart) {
            PlayAnim(0, NAME_PipVStAlEuL, 1.5f);
        } else {
            PlayAnim(0, NAME_PipVStAlEuR, 1.5f);
        }
        rRotAfterRM = 0;
        vMoveAfterRM = 79.4f * X + 45.f * Y;
        vMoveAfterRM.Z += 191.5f;
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_TOPPIPE_CR:
        Acceleration = GMath_Zero;
        if (bIsLeftPart) {
            PlayAnim(0, NAME_PipVCrAlEuL, 1.5f);
        } else {
            PlayAnim(0, NAME_PipVCrAlEuR, 1.5f);
        }
        rRotAfterRM = 0;
        vMoveAfterRM = 92.7f * X + 45.f * Y;
        vMoveAfterRM.Z += 143.15f;
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_SPEEDPIPE:
        setPhysics(PHYS_OnPipe, 0, GMath_UnitZ);
        bBeginSpecial12Anim = 0;
        PlayAnim(0, NAME_PipVStAlDn0, 1.f, .2f, 1);
        break;
    case SA_DOWN_TOPPIPE:
        Acceleration = GMath_Zero;
        if (bIsCrouched) {
            ResetCollisionToDefault();
            PlayAnim(0, NAME_PipVCrAlBuL, 1.5f);
            rRotAfterRM = 0x8000;
            vMoveAfterRM = 82.7f * X + 35.f * Y;
            vMoveAfterRM.Z -= 179.6f;
        } else {
            PlayAnim(0, NAME_PipVStAlBuL, 1.5f);
            rRotAfterRM = 0x8000;
            vMoveAfterRM = 96.3f * X + 38.67f * Y;
            vMoveAfterRM.Z -= 181.7f;
        }
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_DOWN_TOPPIPE2:
        Acceleration = GMath_Zero;
        if (bIsCrouched) {
            ResetCollisionToDefault();
            PlayAnim(0, NAME_PipVCrAlBuR, 1.5f);
            rRotAfterRM = 0x8000;
            vMoveAfterRM = 82.7f * X + -35.f * Y;
            vMoveAfterRM.Z -= 179.6f;
        } else {
            PlayAnim(0, NAME_PipVStAlBuR, 1.5f);
            rRotAfterRM = 0x8000;
            vMoveAfterRM = 97.3f * X + -39.17f * Y;
            vMoveAfterRM.Z -= 186.15f;
        }
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_ON_PIPE2L:
        setPhysics(PHYS_OnPipe, 0, GMath_UnitZ);
        bIsLeftPart = 1;
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        fBlendCoeffWalkAnim = 131.f;
        ForwardAnim = NAME_PipVStAlUpRL;
        PlayAnim(0, NAME_PipVStAlNtL, 1.f, 0.f, 1);
        Velocity = GMath_Zero;
        break;
    case SA_ON_PIPE2:
        setPhysics(PHYS_OnPipe, 0, GMath_UnitZ);
        bIsLeftPart = 0;
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        fBlendCoeffWalkAnim = 131.f;
        ForwardAnim = NAME_PipVStAlUpRL;
        PlayAnim(0, NAME_PipVStAlNtL, 1.f, 0.f, 1, 0, 0, 1);
        Velocity = GMath_Zero;
        break;
    case SA_CHANGE_PIPEV_L:
        if (bIsLeftPart) {
            PlayAnim(0, NAME_PipVStAlTrLL);
        } else {
            PlayAnim(0, NAME_PipVStAlTrRL);
        }
        rRotAfterRM = 0x8000;
        vMoveAfterRM = (2.f * m_PipeArmsZone.X + 16.f) * X;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_CHANGE_PIPEV_R:
        if (bIsLeftPart) {
            PlayAnim(0, NAME_PipVStAlTrRL, 1.f, .1f, 0, 0, 0, 1);
        } else {
            PlayAnim(0, NAME_PipVStAlTrLL, 1.f, .1f, 0, 0, 0, 1);
        }
        rRotAfterRM = 0x8000;
        vMoveAfterRM = (2.f * m_PipeArmsZone.X + 16.f) * X;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_AFTER_CHANGE_PIPEV:
        setPhysics(PHYS_OnPipe, 0, GMath_UnitZ);
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        if (bIsLeftPart) {
            PlayAnim(0, NAME_PipVStAlNtL, 1.f, 0.f, 1);
        } else {
            PlayAnim(0, NAME_PipVStAlNtL, 1.f, 0.f, 1, 0, 0, 1);
        }
        Velocity = GMath_Zero;
        break;
    case SA_TR_ORTHOPIPE_L:
        PlayAnim(0, NAME_PipHStAlTuL);
        rRotAfterRM = -0x4000;
        vMoveAfterRM = 30.f * X + -30.f * Y;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_TR_ORTHOPIPE_R:
        PlayAnim(0, NAME_PipHStAlTuR);
        rRotAfterRM = 0x4000;
        vMoveAfterRM = 30.f * X + 30.f * Y;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_BERSERK_ATTACK:
        IK_Type = IKT_NONE;
        PlayAnim(0, NAME_AtakStAlTu);
        rRotAfterRM = 0;
        vMoveAfterRM = GMath_Zero;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        break;
    case SA_BARRIER_ABOVE_LEDGE_CR:
        PlayAnim(0, NAME_LedgCrNwUp0);
        rRotAfterRM = 0;
        vMoveAfterRM = GMath_Zero;
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_TR_PIPELEDGE_R:
        PlayAnim(0, NAME_PipVStLgEuR);
        TypeLedge = LEDGE_NORMAL;
        rRotAfterRM = 0;
        vMoveAfterRM = 14.f * X - -45.f * Y;
        vMoveAfterRM.Z -= 27.f;
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_TR_PIPELEDGE_L:
        PlayAnim(0, NAME_PipVStLgEuR, 1.f, .1f, 0, 0, 0, 1);
        TypeLedge = LEDGE_NORMAL;
        rRotAfterRM = 0;
        vMoveAfterRM = 14.f * X + -45.f * Y;
        vMoveAfterRM.Z -= 27.f;
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_TR_LEDGEPIPE_R:
        PlayAnim(0, NAME_PipVStLgBuR, 1.f, .1f, 0, 0, 0, 1);
        rRotAfterRM = 0;
        bInvertNextLeftPart = 1;
        vMoveAfterRM = -14.f * X - -45.f * Y;
        vMoveAfterRM.Z += 8.f;
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_TR_LEDGEPIPE_L:
        PlayAnim(0, NAME_PipVStLgBuR);
        rRotAfterRM = 0;
        vMoveAfterRM = vMoveAfterRM = -14.f * X + -45.f * Y;
        vMoveAfterRM.Z += 8.f;
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_CHANGESIDELADDER_L:
        PlayAnim(0, NAME_LaddStAlTuR, 1.f, 0.f, 0, 0, 0, 1);
        rRotAfterRM = 0x8000;
        vMoveAfterRM = 2.f * m_NarrowLadderArmsZone.X * X;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_CHANGESIDELADDER_R:
        PlayAnim(0, NAME_LaddStAlTuR, 1.f, 0.f);
        rRotAfterRM = 0x8000;
        vMoveAfterRM = 2.f * m_NarrowLadderArmsZone.X * X;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_AFTER_CHANGESIDELADDER:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        PlayAnim(0, NAME_LaddStAlNt0, 1.f, .1f, 1);
        Velocity = GMath_Zero;
        break;
    case SA_LADDER_GRAB:
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        ClientSmoothFlags = 1;
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        if (bIsCrouched) {
            PlayAnim(0, NAME_LaddStAlIOR, 1.5f, .2f);
        } else {
            PlayAnim(0, NAME_LaddStAlIOR, 1.5f);
        }
        break;
    case SA_LADDER_GRABW:
        ClientSmoothFlags = 1;
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LaddStSpIOL, 1.f, 0.f);
        break;
    case SA_LADDER_DOWNW:
        rRotAfterRM = 0x8000;
        vMoveAfterRM = GMath_Zero;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        if (bIsLeftPart) {
            PlayAnim(0, NAME_LaddStEdIOL, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_LaddStEdIOR, 1.f, 0.f);
        }
        break;
    case SA_LADDER_GRABFALL:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LaddStAlBg0);
        break;
    case SA_LADDER_CATCH:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LaddStAlCt0);
        break;
    case SA_ON_LADDER:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        bIsLeftPart = 0;
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        fBlendCoeffWalkAnim = 128.f;
        ForwardAnim = NAME_LaddStAlUpLR;
        PlayAnim(0, NAME_LaddStAlNtL, 1.f, .2f, 1, 0, 0, 1);
        Velocity = GMath_Zero;
        break;
    case SA_ON_LADDERW:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        bIsLeftPart = 1;
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        fBlendCoeffWalkAnim = 128.f;
        ForwardAnim = NAME_LaddStAlUpLR;
        PlayAnim(0, NAME_LaddStAlNtL, 1.f, .2f, 1);
        Velocity = GMath_Zero;
        break;
    case SA_LADDER_TOTOP_R:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        bBeginSpecial12Anim = 0;
        PlayAnim(0, NAME_LaddStAlEuR, 1.f, 0.f);
        break;
    case SA_LADDER_TOTOP_L:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        bBeginSpecial12Anim = 0;
        PlayAnim(0, NAME_LaddStAlEuL, 1.f, 0.f);
        break;
    case SA_ON_LADDERTOP:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LaddStAlNt0, 1.f, 0.f, 1);
        break;
    case SA_LADDER_TOP:
        Acceleration = GMath_Zero;
        if (SPawnType == SPAWNOFFENSE) {
            PlayAnim(0, NAME_LaddStAlEu0, 1.5f, 0.f);
            rRotAfterRM = 0;
            vMoveAfterRM = 73.9f * X;
            vMoveAfterRM.Z += 192.f;
        } else {
            PlayAnim(0, NAME_LaddStAlEu2, 1.f, 0.f);
            rRotAfterRM = 0;
            vMoveAfterRM = 68.8f * X;
            vMoveAfterRM.Z += 196.f;
        }
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_LADDER_TOP_CR:
        Acceleration = GMath_Zero;
        if (SPawnType == SPAWNOFFENSE) {
            PlayAnim(0, NAME_LaddCrAlEu0, 1.5f, 0.f);
            rRotAfterRM = 0;
            vMoveAfterRM = 75.f * X;
            vMoveAfterRM.Z += 156.f;
            iLockRootMotionType = 1;
        } else {
            PlayAnim(0, NAME_LaddCrSpEu2, 1.f, 0.f);
            rRotAfterRM = 0;
            vMoveAfterRM = GMath_Zero;
            iLockRootMotionType = 1;
        }
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_BACK_LADDER_TOP:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LaddStAlEuR, 1.f, 0.f, 0, 1);
        break;
    case SA_LADDER_DOWN_FROM_TOP:
        ClientSmoothFlags = 1;
        Acceleration = GMath_Zero;
        if (bIsCrouched) {
            ResetCollisionToDefault();
            if (SPawnType == SPAWNOFFENSE) {
                PlayAnim(0, NAME_LaddCrAlBu0, 1.5f, 0.f);
                rRotAfterRM = 0x8000;
                vMoveAfterRM = GMath_Zero;
                iLockRootMotionType = 3;
            } else {
                PlayAnim(0, NAME_LaddCrSpBu2, 1.f, 0.f);
                rRotAfterRM = 0x8000;
                vMoveAfterRM = GMath_Zero;
                iLockRootMotionType = 3;
            }
        } else {
            if (SPawnType == SPAWNOFFENSE) {
                PlayAnim(0, NAME_LaddStAlBu0, 1.5f, 0.f);
                rRotAfterRM = 0x8000;
                vMoveAfterRM = GMath_Zero;
                iLockRootMotionType = 3;
            } else {
                PlayAnim(0, NAME_LaddStSpBu2, 1.f, 0.f);
                rRotAfterRM = 0x8000;
                vMoveAfterRM = GMath_Zero;
                iLockRootMotionType = 3;
            }
        }
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        break;
    case SA_SPEED_LADDER_FROM_TOP:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        bBeginSpecial12Anim = 0;
        PlayAnim(0, NAME_LaddStAlDn0, 1.f, .2f, 1);
        break;
    case SA_SPEEDLADDER:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        bBeginSpecial12Anim = 0;
        PlayAnim(0, NAME_LaddStAlDn0, 1.f, .2f, 1);
        break;
    case SA_ON_STOPLADDER:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        PlayAnim(0, NAME_LaddStAlNt0, 1.f, .1f, 1);
        break;
    case SA_LADDER_UP2:
        setPhysics(PHYS_OnLadder, 0, GMath_UnitZ);
        bBeginSpecial12Anim = 0;
        PlayAnim(0, NAME_LaddStAlBgR, 1.f, 0.f);
        break;
    case SA_GRAB_REPOS:
        if (m_AttackTarget) {
            m_AttackTarget->SetCollision(1, 0, 0);
        }
        // Falls through.
    case SA_REPOS:
        fPhysReposLinearSpeed = 180.f;
        setPhysics(PHYS_Repositionnal, 0, GMath_UnitZ);
        bServerControlsRepos = 0;
        bUseAdditionnalPhysicsForRepos = 1;
        break;
    case SA_SERVER_REPOS:
        fPhysReposLinearSpeed = 220.f;
        setPhysics(PHYS_Repositionnal, 0, GMath_UnitZ);
        bUseAdditionnalPhysicsForRepos = 1;
        bServerControlsRepos = 1;
        break;
    case SA_FAST_REPOS:
        fPhysReposLinearSpeed = 300.f;
        setPhysics(PHYS_Repositionnal, 0, GMath_UnitZ);
        bServerControlsRepos = 0;
        bUseAdditionnalPhysicsForRepos = 1;
        break;
    case SA_FAST_REPOS_SANS_RECAL:
        fPhysReposLinearSpeed = 300.f;
        setPhysics(PHYS_Repositionnal, 0, GMath_UnitZ);
        bServerControlsRepos = 0;
        bUseAdditionnalPhysicsForRepos = 1;
        bKeepLocalVandammePos = 1;
        bNoReposAtEnd = 1;
        break;
    case SA_FEETLEDGE:
        vMoveAfterRM = 112.4f * X + 39.f * Z;
        rRotAfterRM = 0;
        iLockRootMotionType = 3;
        if (Velocity.Z < -100.f) {
            bIsLeftPart = !bIsLeftPart;
        }
        fTimeOfFeetLedge = Level->TimeSeconds;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        if (bIsLeftPart) {
            PlayAnim(0, NAME_LedgStAlFtL);
        } else {
            vMoveAfterRM -= 17.f * X;
            PlayAnim(0, NAME_LedgStAlFtR);
        }
        break;
    case SA_FEETLEDGE_DETECT:
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        TypeLedge = LEDGE_FEET;
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        break;
    case SA_WAISTLEDGE:
        rRotAfterRM = 0;
        vMoveAfterRM = 56.f * X + 0.f * Y + 114.5f * Z;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_LedgStAlQk0, 1.3f, 0.f);
        break;
    case SA_WAISTLEDGE_DETECT:
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        TypeLedge = LEDGE_WAIST;
        PlayAnim(0, NAME_LedgStAlBQ0, 50.f, .08f);
        break;
    case SA_WAISTLEDGE_CR:
        rRotAfterRM = 0;
        vMoveAfterRM = 77.f * X + 0.f * Y + 136.7f * Z;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_LedgCrAlQk0, 1.2f, 0.f);
        break;
    case SA_BARRIER_JUMP_DETECT:
        Instance->ApplyBlendParams(15, 0.f, 0.f, 0.f, NAME_None, 0);
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        TypeLedge = LEDGE_BARRIER;
        PlayAnim(0, NAME_JumpStAlBr0);
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        break;
    case SA_BARRIER_JUMP:
        rRotAfterRM = 0;
        vMoveAfterRM = 140.f * X + 20.f * Y + 12.8f * Z;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_JumpStAlBr0);
        break;
    case SA_LEDGE_BARRIER:
        rRotAfterRM = 0;
        vMoveAfterRM = 95.f * X + 0.f * Y + 121.f * Z;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_LedgStAlRb0);
        break;
    case SA_HOIST_P_STOP:
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        bReadyForHoistClimb = 0;
        break;
    case SA_HOIST_P_LEAVE:
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        bReadyForHoistClimb = 0;
        PlayAnim(0, NAME_LedgStAlNt0, 1.f, .3f, 1);
        break;
    case SA_HOIST_S_FINISH:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        Acceleration = GMath_Zero;
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_CoopDynHstBSGround, 1.f, 0.f);
        break;
    case SA_HOIST_S_BARRIER:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        Acceleration = GMath_Zero;
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_CoopDynHstBSRailUp, 1.f, 0.f);
        break;
    case SA_HOIST_P_WAITING:
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        bReadyForHoistClimb = 1;
        PlayAnim(0, NAME_CoopDynHstBPnt, 1.f, .3f, 1);
        break;
    case SA_HOIST_P_PERFORM:
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        bReadyForHoistClimb = 0;
        PlayAnim(0, NAME_CoopDynHstBP);
        break;
    case SA_HOIST_P_PERFORM_NOWALL:
        setPhysics(PHYS_Ledge, 0, GMath_UnitZ);
        bReadyForHoistClimb = 0;
        PlayAnim(0, NAME_CoopDynHstBPf);
        break;
    case SA_HOIST_S_JUMP_NOWALL:
        if (m_InteractionTarget) {
            m_InteractionTarget->ExecuteAction(SA_HOIST_P_PERFORM_NOWALL);
        }
        Acceleration = GMath_Zero;
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_CoopDynHstBSBgf);
        break;
    case SA_HOIST_S_FINISH_NOWALL:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        Acceleration = GMath_Zero;
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_CoopDynHstBSGroundf, 1.f, 0.f);
        break;
    case SA_HOIST_S_BARRIER_NOWALL:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        Acceleration = GMath_Zero;
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_CoopDynHstBSRailUpf, 1.f, 0.f);
        break;
    case SA_HOIST_S_JUMP:
        if (m_InteractionTarget) {
            m_InteractionTarget->ExecuteAction(SA_HOIST_P_PERFORM);
        }
        Acceleration = GMath_Zero;
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_CoopDynHstBSBg);
        break;
    case SA_SHL_P_STOP:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bReadyForShortLadder = 0;
        break;
    case SA_SHL_P_BEGIN:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (bIsCrouched) {
            PlayAnim(0, NAME_CoopCrAlHpBgP, 1.f, 0.f);
        } else {
            PlayAnim(0, NAME_CoopCrAlHpBgP, 1.f, .5f);
        }
        break;
    case SA_SHL_P_LEAVE:
        bReadyForShortLadder = 0;
        PlayAnim(0, NAME_CoopCrAlHpBgP, 1.f, .1f, 0, 1);
        break;
    case SA_SHL_P_FINISH:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        UnCrouch(0);
        break;
    case SA_WANTS_TO_UNCROUCH:
        UnCrouch(0);
        break;
    case SA_SHL_P_WAITING:
        if (Physics != 5) {
            bReadyForShortLadder = 1;
            PlayAnim(0, NAME_CoopCrAlHpNtP, 1.f, 0.f, 1);
        }
        break;
    case SA_SHL_P_PERFORM:
        bReadyForShortLadder = 0;
        iLockRootMotionType = 3;
        RootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        PlayAnim(0, NAME_CoopCrAlHpEdP);
        break;
    case SA_SHL_S_REPOS:
        fPhysReposLinearSpeed = 380.f;
        bUseAdditionnalPhysicsForRepos = 1;
        setPhysics(PHYS_Repositionnal, 0, GMath_UnitZ);
        bServerControlsRepos = 0;
        break;
    case SA_SHL_S_JUMPWALL:
        if (m_InteractionTarget) {
            m_InteractionTarget->ExecuteAction(SA_SHL_P_PERFORM);
        }
        Acceleration = GMath_Zero;
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_CoopBckFlpToNtS);
        break;
    case SA_SHL_S_JUMP:
        if (m_InteractionTarget) {
            m_InteractionTarget->ExecuteAction(SA_SHL_P_PERFORM);
        }
        Acceleration = GMath_Zero;
        iLockRootMotionType = 1;
        RootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        PlayAnim(0, NAME_CoopBtwAlHpEdS);
        break;
    case SA_BTW_ENTER:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        ClientSmoothFlags = 0;
        if (bIsCrouched) {
            PlayAnim(0, NAME_BackCrAlBg0, 1.f, .05f);
        } else {
            PlayAnim(0, NAME_BackStAlBg0, 1.f, .05f);
        }
        break;
    case SA_BTW_ENTERBACK:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        ClientSmoothFlags = 0;
        if (bIsCrouched) {
            PlayAnim(0, NAME_BackCrAlEd0, 1.f, 0.f, 0, 1);
        } else {
            PlayAnim(0, NAME_BackStAlEd0, 1.f, 0.f, 0, 1);
        }
        break;
    case SA_BTW_END:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (bIsCrouched) {
            PlayAnim(0, NAME_BackCrAlEd0, 1.f, .05f);
        } else {
            PlayAnim(0, NAME_BackStAlEd0, 1.f, .05f);
        }
        break;
    case SA_BTW_CORNER:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        BlendChangeTime = 20.f;
        if (bIsCrouched) {
            PlayAnim(0, NAME_BackCrAlTr0, 1.f, .4f);
        } else {
            PlayAnim(0, NAME_BackStAlTr0, 1.f, .4f);
        }
        break;
    case SA_BTW_CORNEROFF:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        BlendChangeTime = .2f;
        eventAnimateBTW();
        break;
    case SA_BTW_LEFT:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (bIsCrouched) {
            BTW = BTWCrouchLeft;
        } else {
            BTW = BTWStandLeft;
        }
        IK_Type = IKT_BTW;
        eventAnimateBTW();
        break;
    case SA_BTW_RIGHT:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (bIsCrouched) {
            BTW = BTWCrouchRight;
        } else {
            BTW = BTWStandRight;
        }
        IK_Type = IKT_BTW;
        eventAnimateBTW();
        break;
    case SA_BTW_FIRE_LEFT:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (bIsCrouched) {
            BTW = BTWFireCrouchLeft;
        } else {
            BTW = BTWFireStandLeft;
        }
        IK_Type = IKT_BTW;
        eventAnimateBTW();
        break;
    case SA_BTW_FIRE_RIGHT:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        if (bIsCrouched) {
            BTW = BTWFireCrouchRight;
        } else {
            BTW = BTWFireStandRight;
        }
        IK_Type = IKT_BTW;
        eventAnimateBTW();
        break;
    case SA_BTW_FIRE_ST_LEFT_TR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(14, NAME_BackStSpBgL, 1.f, 0.f);
        break;
    case SA_BTW_FIRE_ST_RIGHT_TR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(14, NAME_BackStSpBgR, 1.f, 0.f);
        break;
    case SA_BTW_FIRE_ST_LEFT_UNTR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(14, NAME_BackStSpBgL, 1.f, 0.f, 0, 1);
        break;
    case SA_BTW_FIRE_ST_RIGHT_UNTR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(14, NAME_BackStSpBgR, 1.f, 0.f, 0, 1);
        break;
    case SA_BTW_FIRE_CR_LEFT_TR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(14, NAME_BackCrSpBgL, 1.f, 0.f);
        break;
    case SA_BTW_FIRE_CR_RIGHT_TR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(14, NAME_BackCrSpBgR, 1.f, 0.f);
        break;
    case SA_BTW_FIRE_CR_LEFT_UNTR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(14, NAME_BackCrSpBgL, 1.f, 0.f, 0, 1);
        break;
    case SA_BTW_FIRE_CR_RIGHT_UNTR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        Instance->ApplyBlendParams(14, 1.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(14, NAME_BackCrSpBgR, 1.f, 0.f, 0, 1);
        break;
    case SA_BTW_CR:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        BTW = BTWCrouch;
        IK_Type = IKT_BTW;
        eventAnimateBTW();
        break;
    case SA_BTW_ST:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        BTW = BTWStand;
        IK_Type = IKT_BTW;
        eventAnimateBTW();
        break;
    case SA_BTW_OUT:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        eventRemoveBTWArmControl();
        OldBTW = BTW;
        BTW = NOBTW;
        IK_Type = IKT_WEAPONLOADED;
        bWeaponTransit = 0;
        Instance->ApplyBlendParams(14, 0.f, 0.f, 0.f, NAME_None, 0);
        Instance->SetAnimRate(14, 0.f);
        break;
    case SA_SWM_MAINTAIN:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayAnim(0, NAME_ButtStAINt0, 1.f, .1f, 1);
        break;
    case SA_SWM_ENTER:
        IK_Type = IKT_NONE;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        Instance->ApplyBlendParams(24, 0.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(0, NAME_ButtStAIFd0);
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        break;
    case SA_SWM_BACK:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayAnim(0, NAME_ButtStAIFd0, 1.f, 0.f, 0, 1);
        break;
    case SA_HACK_ENTER:
        IK_Type = IKT_NONE;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        Instance->ApplyBlendParams(24, 0.f, 0.f, 0.f, NAME_None, 0);
        PlayAnim(0, NAME_HackStAlBg0);
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        break;
    case SA_HACK_ENTERBACK:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayAnim(0, NAME_HackStAlBg0, 1.f, 0.f, 0, 1);
        break;
    case SA_COMPUTER_ENTER:
        IK_Type = IKT_NONE;
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayAnim(0, NAME_KbrdStAlBg0);
        if (bQuickGadgetHasBegun) {
            Instance->BlendToAlpha(22, 0.f, .1f);
            bQuickGadgetHasBegun = 0;
            eventNotifyQuickLaunch();
        }
        break;
    case SA_COMPUTER_ENTERBACK:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayAnim(0, NAME_KbrdStAlBg0, 1.f, 0.f, 0, 1);
        break;
    case SA_COMPUTER_LOOP:
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
        PlayAnim(0, NAME_KbrdStAlNt0, 1.f, 0.f, 1);
        break;
    case SA_PIPH_GRAB:
        PipHFire = NoPipHFire;
        IK_Type = IKT_PIPH;
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PlayAnim(0, NAME_PipHstAlBg0);
        break;
    case SA_ON_PIPEH:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PipHFire = NoPipHFire;
        SetHorizontalPipeAnimations();
        PlayAnim(0, NAME_PipHStAlNt0, 1.f, 0.f, 1);
        break;
    case SA_PIPH_UP4:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PipHFire = NoPipHFire;
        SetColForPipe4();
        FadeChannels(2, 14, 10000.f);
        PlayAnim(0, NAME_PipHPrAlBg0, 1.f, 0.f);
        break;
    case SA_ON_PIPEH_4:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PipHFire = PipH4NoFire;
        SetProneHorizontalPipeAnimations();
        PlayAnim(0, NAME_PipHPrAlNt0, 1.f, 0.f, 1);
        break;
    case SA_PIPH_TURN:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PipHFire = NoPipHFire;
        FadeChannels(2, 14, 10000.f);
        PlayAnim(0, NAME_PipHStAlTr0, 1.f, 0.f);
        break;
    case SA_PIPH_DOWN2:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PipHFire = NoPipHFire;
        SetColAfterPipe4(0);
        FadeChannels(2, 14, 10000.f);
        PlayAnim(0, NAME_PipHPrAlEd0, 1.f, 0.f);
        break;
    case SA_PIPH_TR_FIRE4:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PlayAnim(0, NAME_PipHStSpBg2);
        RunAnim = NAME_PipHPrAlUL1;
        ForwardAnim = NAME_PipHPrAlUR1;
        LeftAnim = NAME_PipHPrAlDL1;
        RightAnim = NAME_PipHPrAlDR1;
        break;
    case SA_PIPH_FIRE4:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        RunAnim = NAME_PipHPrAlUL1;
        ForwardAnim = NAME_PipHPrAlUR1;
        LeftAnim = NAME_PipHPrAlDL1;
        RightAnim = NAME_PipHPrAlDR1;
        PipHFire = PipH4;
        PlayAnim(0, NAME_PipHStSpNt2, 1.f, 0.f, 1);
        break;
    case SA_PIPH_FIRE_TR4:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PipHFire = NoPipHFire;
        PlayAnim(0, NAME_PipHStSpEd2, 1.f, 0.f);
        break;
    case SA_PIPH_TR_FIRE2:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        bWeaponTransit = 1;
        PlayAnim(0, NAME_PipHStAlBg1);
        RunAnim = NAME_PipHStAlUL1;
        ForwardAnim = NAME_PipHStAlUR1;
        LeftAnim = NAME_PipHStAlDL1;
        RightAnim = NAME_PipHStAlDR1;
        break;
    case SA_PIPH_FIRE2:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        bWeaponTransit = 0;
        RunAnim = NAME_PipHStAlUL1;
        ForwardAnim = NAME_PipHStAlUR1;
        LeftAnim = NAME_PipHStAlDL1;
        RightAnim = NAME_PipHStAlDR1;
        PipHFire = PipH2;
        PlayAnim(0, NAME_PipHStSpNt1, 1.f, 0.f, 1);
        break;
    case SA_PIPH_FIRE_TR2:
        setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
        PipHFire = NoPipHFire;
        PlayAnim(0, NAME_PipHStAlEd1, 1.f, 0.f);
        break;
    case SA_PIPH_JUMP4:
        SetColAfterPipe4(0);
        PipHFire = NOPipH;
        IK_Type = IKT_WEAPONLOADED;
        FadeChannels(2, 14, 10000.f);
        PlayAnim(0, NAME_PipHStSpFl0, 1.f, 0.f);
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        break;
    case SA_PIPH_JUMPFIRE4:
        PipHFire = NoPipHFire;
        IK_Type = IKT_WEAPONLOADED;
        bWeaponTransit = 1;
        FadeChannels(2, 14, 10000.f);
        SetColAfterPipe4(0);
        PlayAnim(0, NAME_PipHStSpFl2, 2.f, 0.f);
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
        break;
    case SA_TR_PIPEV_H:
        ClientSmoothFlags = 0;
        IK_Type = IKT_PIPH;
        iLockRootMotionType = 3;
        RootMotionAdditionnalPhysics = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = FVector(0.f, 0.f, -5.6f);
        rRotAfterRM = 0x8000;
        if (bIsLeftPart) {
            PlayAnim(0, NAME_PipVStAlBhL);
        } else {
            PlayAnim(0, NAME_PipVStAlBhR);
        }
        break;
    case SA_TR_PIPEV_H_DOWN:
        IK_Type = IKT_PIPH;
        iLockRootMotionType = 3;
        RootMotionAdditionnalPhysics = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = 97.9f * X + 0.f * Y;
        vMoveAfterRM.Z -= 207.2f;
        rRotAfterRM = 0;
        if (bIsLeftPart) {
            PlayAnim(0, NAME_PipVStAlBDL);
        } else {
            PlayAnim(0, NAME_PipVStAlBDR);
        }
        break;
    case SA_TR_PIPEH_V:
        IK_Type = IKT_NONE;
        iLockRootMotionType = 3;
        RootMotionAdditionnalPhysics = 0;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = FVector(0.f, 0.f, 21.5f);
        rRotAfterRM = 0;
        PlayAnim(0, NAME_PipHStAlBV0);
        break;
    case SA_TR_PIPEH_V_UP:
        IK_Type = IKT_NONE;
        iLockRootMotionType = 3;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 0;
        vMoveAfterRM = 86.35f * X;
        vMoveAfterRM.Z += 205.f;
        rRotAfterRM = 0x8000;
        PlayAnim(0, NAME_PipHStAlBu0);
        break;
    case SA_PICKUP_CR_FD:
        PlayAnim(0, NAME_PickCrAlFd0);
        break;
    case SA_PICKUP_CR_UP:
        PlayAnim(0, NAME_PickCrAlUp0);
        break;
    case SA_PICKUP_ST_FD:
        PlayAnim(0, NAME_PickStAlFd0);
        break;
    case SA_PICKUP_ST_UP:
        PlayAnim(0, NAME_PickStAlUp0);
        break;
    case SA_THROW_ENTER:
        if (bIsCrouched) {
            PlayAnim(0, NAME_ThroCrAlBgH);
        } else {
            PlayAnim(0, NAME_ThroStAlBgH);
        }
        break;
    case SA_THROW_LOOP:
        if (bIsCrouched) {
            PlayAnim(0, NAME_ThroCrAlNtH, 1.f, 0.f, 1);
        } else {
            PlayAnim(0, NAME_ThroStAlNtH, 1.f, 0.f, 1);
        }
        break;
    case SA_THROW:
        if (bIsCrouched) {
            PlayAnim(0, NAME_ThroCrAlEdH, 1.f, 0.f, 1);
        } else {
            PlayAnim(0, NAME_ThroStAlEdH, 1.f, 0.f, 1);
        }
        break;
    case SA_THROW_LEAVE:
        if (bIsCrouched) {
            PlayAnim(0, NAME_ThroCrAlBgH, 1.f, 0.f, 0, 1);
        } else {
            PlayAnim(0, NAME_ThroStAlBgH, 1.f, 0.f, 0, 1);
        }
        break;
    case SA_TERMINATEPAWN_BEGIN:
        if (SPawnType == SPAWNDEFENSE) {
            IK_Type = IKT_NONE;
            iLockRootMotionType = 5;
            RootMotionAdditionnalPhysics = 1;
            setPhysics(PHYS_None, 0, GMath_UnitZ);
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            bUseRootMotionAdditionnalPhysics = 1;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
            PlayAnim(0, NAME_AtakDnMmBg2, 1.f, .15f);
            if (m_PawnToTerminate) {
                m_PawnToTerminate->ExecuteAction(SA_TERMINATEPAWN_BEGIN);
            }
        } else {
            setPhysics(PHYS_None, 0, GMath_UnitZ);
            PlayAnim(0, NAME_AtkdDnMmBg0, 1.f, .15f);
        }
        break;
    case SA_TERMINATEPAWN_KILL:
        if (SPawnType == SPAWNDEFENSE) {
            setPhysics(PHYS_None, 0, GMath_UnitZ);
            PlayAnim(0, NAME_AtakDnMmKo2, 1.f, 0.f);
            if (m_PawnToTerminate) {
                m_PawnToTerminate->ExecuteAction(SA_TERMINATEPAWN_KILL);
            }
        } else {
            PlayAnim(0, NAME_AtkdDnMmKo0, 1.f, 0.f);
        }
        break;
    case SA_TERMINATEPAWN_RELEASE:
        if (SPawnType == SPAWNOFFENSE) {
            PlayAnim(0, NAME_AtkdDnMmEd0);
        }
        break;
    case SA_COUNTER_GRAB_GO:
        FadeChannels(1, 25, .1f);
        if (SPawnType == SPAWNDEFENSE) {
            iLockRootMotionType = 1;
            RootMotionAdditionnalPhysics = 1;
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            bUseRootMotionAdditionnalPhysics = 0;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
            PlayAnim(0, NAME_GrbdStMmEd, 1.f, 0.f);
            if (m_AttackedBy) {
                m_AttackedBy->ExecuteAction(SA_COUNTER_GRAB_GO);
            }
        } else {
            iLockRootMotionType = 5;
            RootMotionAdditionnalPhysics = 1;
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            bUseRootMotionAdditionnalPhysics = 1;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
            PlayAnim(0, NAME_GrabStMmEd1, 1.f, 0.f);
        }
        break;
    case SA_GRABFROMLEDGE_BEGIN:
        PlayAnim(0, NAME_GrabLgBgRail, 1.f, 0.f);
        break;
    case SA_GRABFROMLEDGE_GO:
        if (SPawnType == SPAWNOFFENSE) {
            iLockRootMotionType = 1;
            RootMotionAdditionnalPhysics = 0;
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            bUseRootMotionAdditionnalPhysics = 0;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
            PlayAnim(0, NAME_GrabLgEdRail);
            if (m_AttackTarget) {
                m_AttackTarget->ExecuteAction(SA_GRABFROMLEDGE_GO);
            }
        } else {
            iLockRootMotionType = 1;
            RootMotionAdditionnalPhysics = 0;
            setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
            bUseRootMotionAdditionnalPhysics = 0;
            vMoveAfterRM = GMath_Zero;
            rRotAfterRM = 0;
            PlayAnim(0, NAME_GrbdStLgRail);
        }
        break;
    case SA_BOMB:
        if (bIsCrouched) {
            PlayAnim(0, NAME_MineCrAlBg0);
        } else {
            PlayAnim(0, NAME_MineStAlBg0);
        }
        break;
    case SA_BOMB_END:
        if (bIsCrouched) {
            PlayAnim(0, NAME_MineCrAlEd0);
        } else {
            PlayAnim(0, NAME_MineStAlEd0);
        }
        break;
    case SA_PICKUP_FLAG:
        PlayAnim(0, NAME_ExtrStAlBg0);
        break;
    case SA_DROP_FLAG:
        PlayAnim(0, NAME_ExtrStAlEd0);
        break;
    case SA_CHARGING_END:
    case SA_LAND_ST_2H:
    case 260:
    case 261:
    case 262:
    case 263:
    case 264:
    case 265:
    case 266:
    case 267:
    case 270:
    case SA_HOIST_P_BEGIN:
    case 298:
    case 299:
    case SA_COUNTER_GRAB_LOOP:
        break;
    }
    if (!PreviousBTW && BTW)
        initSlowReplication = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ExecuteAction(ASBasePawn *Pawn, INT Action)
{
    Escape((void *)&GMath_Zero);
    Escape((void *)&GMath_UnitZ);
    Pawn->ExecuteAction(Action);
}

// Never a unit of its own: the function's unit is actor/actor_set_collision.cpp. This copy is on
// the pawn header's classes, whose IsA has no body in sight. Retail calls IsA.

// The link reads the functions below as context. Other sources record them.

enum { TRACE_AllColliding = 0x9f };

// The octree with the members the encroachment check uses.
class FCollisionOctree : public FCollisionOctreeA {
public:
    class FOctreeNode *RootNode;
    INT OctreeTag;
    FCheckResult *Result;
    FMemStack *ResultStack;
    BYTE unk_10[0x58 - 0x10];
    DWORD ResultTraceFlags;
    DWORD ResultExtraFlags;
    AActor *ResultActor;
    FLOAT unk_64;
    FBox ResultBox;

    FCheckResult *ActorEncroachmentCheck(FMemStack &Mem, AActor *Actor, FVector Location,
                                         FRotator Rotation, DWORD TraceFlags, DWORD ExtraNodeFlags);
};
inline FCollisionOctree *GetHash(AActor *Actor) { return (FCollisionOctree *)GetHash(Actor); }

// The array of actors an actor touches.
class FTouchingArray : public TArray<AActor *> {
public:
    UBOOL ContainsItem(AActor *const &Item) const
    {
        for (INT Index = 0; Index < ArrayNum; Index++) {
            if (((AActor **)Data)[Index] == Item)
                return 1;
        }
        return 0;
    }
};
inline FTouchingArray &Touched(AActor *Actor) { return (FTouchingArray &)Actor->Touching; }

UBOOL ActorsRelated_91680(AActor *A, AActor *B);

// AActor::SetCollision
void AActor::SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers)
{
    UBOOL bOldCollideActors = bCollideActors;
    if (bCollideActors && GetHash(this))
        GetHash(this)->RemoveActor(this);
    if (bCollideActors && !NewCollideActors) {
        for (INT i = 0; i < Touching.ArrayNum;) {
            if (Touched(this)(i))
                Touched(this)(i)->EndTouch(this, 0);
            else
                i++;
        }
    }
    bCollideActors = NewCollideActors;
    bBlockActors = NewBlockActors;
    bBlockPlayers = NewBlockPlayers;
    if (bCollideActors && GetHash(this))
        GetHash(this)->AddActor(this);
    if (NewCollideActors && !bOldCollideActors) {
        FMemMark Mark(GMem);
        FCheckResult *FirstHit = GetHash(this)
            ? GetHash(this)->ActorEncroachmentCheck(GMem, this, Location, Rotation,
                                                        TRACE_AllColliding, 0)
            : 0;
        for (FCheckResult *Test = FirstHit; Test; Test = Test->Next) {
            if (Test->Actor != this && !ActorsRelated_91680(Test->Actor, this)
                && Test->Actor != (AActor *)Level && !IsBlockedBy(Test->Actor))
                BeginTouch(Test->Actor, Test->Location, Test->Normal);
        }
        Mark.Pop();
    }
    bNetDirty = 1;
}

class UCollisionPrimitive : public UPrimitive {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual FBox GetCollisionBoundingBox(const AActor *Owner) const;
};
struct FOctreeNodeBounds {
    FVector Center;
    FLOAT HalfExtent;
};
extern FOctreeNodeBounds RootNodeBounds;
class FOctreeNode {
public:
    void ActorEncroachmentCheck(FCollisionOctree *Octree, FOctreeNodeBounds *Bounds);
};
template<class T> inline void Swap(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}
// FAKEMATCH: the original is the encroachment check of the collision octree. Its unit is elsewhere.
__declspec(noinline) FCheckResult *FCollisionOctree::ActorEncroachmentCheck(
    FMemStack &Mem, AActor *Actor, FVector Location, FRotator Rotation, DWORD TraceFlags,
    DWORD ExtraNodeFlags)
{
    ResultStack = &Mem;
    ResultTraceFlags = TraceFlags;
    ResultExtraFlags = ExtraNodeFlags;
    Result = 0;
    ResultActor = Actor;
    OctreeTag++;
    Swap(Location, Actor->Location);
    Swap(Rotation, Actor->Rotation);
    ResultBox = ((UCollisionPrimitive *)Actor->GetPrimitive())->GetCollisionBoundingBox(Actor);
    if (ResultBox.Min.X - ResultBox.Max.X != 1.0f)
        RootNode->ActorEncroachmentCheck(this, &RootNodeBounds);
    Swap(Location, Actor->Location);
    Swap(Rotation, Actor->Rotation);
    return Result;
}
static UBOOL TouchTo(AActor *Actor, AActor *Other, const FVector &HitLocation,
                     const FVector &HitNormal)
{
    if (Touched(Actor).ContainsItem(Other))
        return 1;
    Escape(&Actor->Touching);
    Actor->eventTouch(Other, HitLocation, HitNormal);
    return Touched(Actor).ContainsItem(Other);
}
// FAKEMATCH: the original is AActor::BeginTouch. Its unit is elsewhere.
__declspec(noinline) void AActor::BeginTouch(AActor *Other, const FVector &HitLocation,
                                             const FVector &HitNormal)
{
    if (TouchTo(this, Other, HitLocation, HitNormal))
        TouchTo(Other, this, HitLocation,
                FVector(-HitNormal.X, -HitNormal.Y, -HitNormal.Z));
}
void Driver_SetCollision(AActor *Actor, UBOOL C, UBOOL B, UBOOL P)
{
    Escape(&GMem);
    Escape(&RootNodeBounds);
    Actor->SetCollision(C, B, P);
    Escape(GetHash(Actor)->ActorEncroachmentCheck(*(FMemStack *)Actor->Class, Actor,
                                                       Actor->Velocity, Actor->Rotation, C, B));
}
