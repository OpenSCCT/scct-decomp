// move_animations.cpp -- the animations and the speeds that go with a way to move
// The names of the methods are invented.

#include "../../actor/level_infos.h"
#include "../../object/object_enums.h"
#include "../ai/ai_controller.h"
#include "../ai/pattern.h"
#include "../objects/weapon.h"
#include "ai_pawn.h"
#include "echelon_pawn.h"

// AEPawn::GetMoveSpeed (0x27bd30) -- the speed of a way to move.
FLOAT AEPawn::GetMoveSpeed(INT MoveFlag)
{
    switch (MoveFlag) {
    case MOVE_StandWalk:
        return 150.0f;
    case MOVE_StandJog:
        return 500.0f;
    case MOVE_CrouchWalk:
        return 100.0f;
    case MOVE_CrouchJog:
        return 400.0f;
    }
    return GroundSpeed;
}

// AEPawn::GetAnimSet (0x27c450) -- the animations and the speeds for one way to move.
void AEPawn::GetAnimSet(INT MoveFlag, FAnimSet &Set)
{
    UBOOL bAttacking = 0;
    UBOOL bLight = ((AEAIController *)Controller)->bFlashlight;
    if (((AEAIController *)Controller)->Pattern) {
        if (!((AEAIController *)Controller)->Pattern->bIsCivilian)
            bAttacking = ((AEAIController *)Controller)->Pattern->bInAttack;
        ((AEAIController *)Controller)->Pattern->IsStressed();
    }

    switch (MoveFlag) {
    case MOVE_CombatFastJog:
        Set.m_AimLeft = AWkXLStNmRR;
        Set.m_AimRight = AWkXRStNmRR;
        if (bGunUp) {
            Set.m_WaitStand = AWaitGU;
        } else {
            Set.m_WaitStand = AWaitStPkFd;
        }
        if (bLight) {
            Set.m_MoveStand = AJoggFast_Light;
        } else {
            Set.m_MoveStand = AJoggFast;
        }
        break;
    case MOVE_CombatSlowJog:
        Set.m_AimLeft = AWkXLStNmRR;
        Set.m_AimRight = AWkXRStNmRR;
        if (bGunUp) {
            Set.m_WaitStand = AWaitGU;
            if (bLight) {
                Set.m_MoveStand = AJoggGU_Light;
            } else {
                Set.m_MoveStand = AJoggGU;
            }
        } else {
            Set.m_WaitStand = AWaitStPkFd;
            if (bLight) {
                Set.m_MoveStand = AJoggStNmSl1_Light;
            } else {
                Set.m_MoveStand = AJoggStNmSl;
            }
        }
        break;
    case MOVE_StandJog:
        Set.m_AimLeft = AWkXLStNmRR;
        Set.m_AimRight = AWkXRStNmRR;
        if (bLight) {
            if (bGunUp) {
                Set.m_MoveStand = AJoggGU_Light;
            } else {
                Set.m_MoveStand = AJoggGD_Light;
            }
        } else {
            if (bGunUp) {
                Set.m_MoveStand = AJoggGU;
            } else {
                if (HandItem == CurrentWeapon) {
                    Set.m_MoveStand = AJoggGD;
                } else {
                    Set.m_MoveStand = AJoggNoGun;
                }
            }
        }
        break;
    case MOVE_StandWalk:
        if (bLight) {
            if (bGunUp) {
                if (!bAttacking) {
                    Set.m_WaitStand = AWaitStPkFd;
                    Set.m_MoveStand = AWalkStGURR_Light;
                    Set.m_AimLeft = AWkXLStNmRR;
                    Set.m_AimRight = AWkXRStNmRR;
                    Set.m_StandTurnRightA = ATrnWStNmRA_Light;
                    Set.m_StandTurnRightB = ATrnWStNmRB_Light;
                    Set.m_StandTurnRightC = ATrnWStNmRC_Light;
                    Set.m_StandTurnRightD = ATrnWStNmRD_Light;
                    Set.m_StandTurnLeftA = ATrnWStNmLA_Light;
                    Set.m_StandTurnLeftB = ATrnWStNmLB_Light;
                    Set.m_StandTurnLeftC = ATrnWStNmLC_Light;
                    Set.m_StandTurnLeftD = ATrnWStNmLD_Light;
                    Set.m_vStLRootPos = FVector(3.37f, 1.9f, 0.06f);
                    Set.m_vStRRootPos = FVector(3.37f, 1.9f, 0.06f);
                    Set.m_fStLWalkAnimStartPos = 0.474f;
                    Set.m_fStRWalkAnimStartPos = 0.474f;
                    Set.m_TurnOnSpotLeftA = ATrnOStNmLA_Light;
                    Set.m_TurnOnSpotLeftB = ATrnOStNmLB_Light;
                    Set.m_TurnOnSpotLeftC = ATrnOStNmLC_Light;
                    Set.m_TurnOnSpotRightA = ATrnOStNmRA_Light;
                    Set.m_TurnOnSpotRightB = ATrnOStNmRB_Light;
                    Set.m_TurnOnSpotRightC = ATrnOStNmRC_Light;
                } else {
                    Set.m_WaitStand = AWaitGU;
                    Set.m_MoveStand = AWalkGU_Light;
                    Set.m_AimLeft = AWkXLStGURR;
                    Set.m_AimRight = AWkXRStGURR;
                }
            } else {
                if (!bAttacking) {
                    Set.m_WaitStand = ARelax;
                    Set.m_MoveStand = AWalkStNmRR_Light;
                    Set.m_AimLeft = AWkXLStNmRR;
                    Set.m_AimRight = AWkXRStNmRR;
                    Set.m_StandTurnRightA = ATrnWStNmRA_Light;
                    Set.m_StandTurnRightB = ATrnWStNmRB_Light;
                    Set.m_StandTurnRightC = ATrnWStNmRC_Light;
                    Set.m_StandTurnRightD = ATrnWStNmRD_Light;
                    Set.m_StandTurnLeftA = ATrnWStNmLA_Light;
                    Set.m_StandTurnLeftB = ATrnWStNmLB_Light;
                    Set.m_StandTurnLeftC = ATrnWStNmLC_Light;
                    Set.m_StandTurnLeftD = ATrnWStNmLD_Light;
                    Set.m_vStLRootPos = FVector(3.37f, 1.9f, 0.06f);
                    Set.m_vStRRootPos = FVector(3.37f, 1.9f, 0.06f);
                    Set.m_fStLWalkAnimStartPos = 0.474f;
                    Set.m_fStRWalkAnimStartPos = 0.474f;
                    Set.m_TurnOnSpotLeftA = ATrnOStNmLA_Light;
                    Set.m_TurnOnSpotLeftB = ATrnOStNmLB_Light;
                    Set.m_TurnOnSpotLeftC = ATrnOStNmLC_Light;
                    Set.m_TurnOnSpotRightA = ATrnOStNmRA_Light;
                    Set.m_TurnOnSpotRightB = ATrnOStNmRB_Light;
                    Set.m_TurnOnSpotRightC = ATrnOStNmRC_Light;
                } else {
                    Set.m_WaitStand = AWaitStPkFd;
                    Set.m_MoveStand = AWalkGD_Light;
                    Set.m_AimLeft = AWkXLStGDFd;
                    Set.m_AimRight = AWkXRStGDFd;
                }
            }
        } else {
            if (bGunUp) {
                if (!bAttacking) {
                    Set.m_WaitStand = AWaitGU;
                    Set.m_MoveStand = AWalkStGURR;
                    Set.m_AimLeft = AWkXLStNmRR;
                    Set.m_AimRight = AWkXRStNmRR;
                    Set.m_StandTurnRightA = ATrnWStNmRA;
                    Set.m_StandTurnRightB = ATrnWStNmRB;
                    Set.m_StandTurnRightC = ATrnWStNmRC;
                    Set.m_StandTurnRightD = ATrnWStNmRD;
                    Set.m_StandTurnLeftA = ATrnWStNmLA;
                    Set.m_StandTurnLeftB = ATrnWStNmLB;
                    Set.m_StandTurnLeftC = ATrnWStNmLC;
                    Set.m_StandTurnLeftD = ATrnWStNmLD;
                    Set.m_vStLRootPos = FVector(5.6f, 2.0f, -0.37f);
                    Set.m_vStRRootPos = FVector(5.6f, 2.0f, -0.37f);
                    Set.m_fStLWalkAnimStartPos = 0.474f;
                    Set.m_fStRWalkAnimStartPos = 0.474f;
                    Set.m_TurnOnSpotLeftA = ATrnOStNmLA;
                    Set.m_TurnOnSpotLeftB = ATrnOStNmLB;
                    Set.m_TurnOnSpotLeftC = ATrnOStNmLC;
                    Set.m_TurnOnSpotRightA = ATrnOStNmRA;
                    Set.m_TurnOnSpotRightB = ATrnOStNmRB;
                    Set.m_TurnOnSpotRightC = ATrnOStNmRC;
                } else {
                    Set.m_WaitStand = AWaitGU;
                    Set.m_MoveStand = AWalkGU;
                    Set.m_AimLeft = AWkXLStGURR;
                    Set.m_AimRight = AWkXRStGURR;
                }
            } else {
                if (!bAttacking) {
                    Set.m_WaitStand = ARelax;
                    Set.m_MoveStand = AWalkStNmRR;
                    Set.m_AimLeft = AWkXLStNmRR;
                    Set.m_AimRight = AWkXRStNmRR;
                    Set.m_StandTurnRightA = ATrnWStNmRA;
                    Set.m_StandTurnRightB = ATrnWStNmRB;
                    Set.m_StandTurnRightC = ATrnWStNmRC;
                    Set.m_StandTurnRightD = ATrnWStNmRD;
                    Set.m_StandTurnLeftA = ATrnWStNmLA;
                    Set.m_StandTurnLeftB = ATrnWStNmLB;
                    Set.m_StandTurnLeftC = ATrnWStNmLC;
                    Set.m_StandTurnLeftD = ATrnWStNmLD;
                    Set.m_vStLRootPos = FVector(5.6f, 2.0f, -0.37f);
                    Set.m_vStRRootPos = FVector(5.6f, 2.0f, -0.37f);
                    Set.m_fStLWalkAnimStartPos = 0.474f;
                    Set.m_fStRWalkAnimStartPos = 0.474f;
                    Set.m_TurnOnSpotLeftA = ATrnOStNmLA;
                    Set.m_TurnOnSpotLeftB = ATrnOStNmLB;
                    Set.m_TurnOnSpotLeftC = ATrnOStNmLC;
                    Set.m_TurnOnSpotRightA = ATrnOStNmRA;
                    Set.m_TurnOnSpotRightB = ATrnOStNmRB;
                    Set.m_TurnOnSpotRightC = ATrnOStNmRC;
                } else {
                    Set.m_WaitStand = AWaitGD;
                    Set.m_MoveStand = AWalkGD;
                    Set.m_AimLeft = AWkXLStGDFd;
                    Set.m_AimRight = AWkXRStGDFd;
                }
            }
        }
        break;
    case MOVE_StandWalkSlow:
        Set.m_AimLeft = AWkXLStNmRR;
        Set.m_AimRight = AWkXRStNmRR;
        if (bLight) {
            Set.m_MoveStand = AWalkStNmRS_Light;
            Set.m_WaitStand = ARelax;
            Set.m_StandTurnRightA = ATrnWStNmRA_Light;
            Set.m_StandTurnRightB = ATrnWStNmRB_Light;
            Set.m_StandTurnRightC = ATrnWStNmRC_Light;
            Set.m_StandTurnRightD = ATrnWStNmRD_Light;
            Set.m_StandTurnLeftA = ATrnWStNmLA_Light;
            Set.m_StandTurnLeftB = ATrnWStNmLB_Light;
            Set.m_StandTurnLeftC = ATrnWStNmLC_Light;
            Set.m_StandTurnLeftD = ATrnWStNmLD_Light;
            Set.m_vStLRootPos = FVector(3.37f, 1.9f, 0.06f);
            Set.m_vStRRootPos = FVector(3.37f, 1.9f, 0.06f);
            Set.m_fStLWalkAnimStartPos = 0.474f;
            Set.m_fStRWalkAnimStartPos = 0.474f;
            Set.m_TurnOnSpotLeftA = ATrnOStNmLA_Light;
            Set.m_TurnOnSpotLeftB = ATrnOStNmLB_Light;
            Set.m_TurnOnSpotLeftC = ATrnOStNmLC_Light;
            Set.m_TurnOnSpotRightA = ATrnOStNmRA_Light;
            Set.m_TurnOnSpotRightB = ATrnOStNmRB_Light;
            Set.m_TurnOnSpotRightC = ATrnOStNmRC_Light;
        } else {
            Set.m_MoveStand = AWalkStNmRS;
            Set.m_WaitStand = ARelax;
            Set.m_StandTurnRightA = ATrnWStNmRA;
            Set.m_StandTurnRightB = ATrnWStNmRB;
            Set.m_StandTurnRightC = ATrnWStNmRC;
            Set.m_StandTurnRightD = ATrnWStNmRD;
            Set.m_StandTurnLeftA = ATrnWStNmLA;
            Set.m_StandTurnLeftB = ATrnWStNmLB;
            Set.m_StandTurnLeftC = ATrnWStNmLC;
            Set.m_StandTurnLeftD = ATrnWStNmLD;
            Set.m_vStLRootPos = FVector(5.6f, 2.0f, -0.37f);
            Set.m_vStRRootPos = FVector(5.6f, 2.0f, -0.37f);
            Set.m_fStLWalkAnimStartPos = 0.474f;
            Set.m_fStRWalkAnimStartPos = 0.474f;
            Set.m_TurnOnSpotLeftA = ATrnOStNmLA;
            Set.m_TurnOnSpotLeftB = ATrnOStNmLB;
            Set.m_TurnOnSpotLeftC = ATrnOStNmLC;
            Set.m_TurnOnSpotRightA = ATrnOStNmRA;
            Set.m_TurnOnSpotRightB = ATrnOStNmRB;
            Set.m_TurnOnSpotRightC = ATrnOStNmRC;
        }
        break;
    case MOVE_SearchApproach:
        Set.m_AimLeft = AWkXLStGDFA;
        Set.m_AimRight = AWkXRStGDFA;
        if (bLight) {
            Set.m_MoveStand = AWalkStGDFA_Light;
        } else {
            Set.m_MoveStand = AWalkStGDFA;
        }
        break;
    case MOVE_SearchApproachStressed:
        Set.m_AimLeft = AWkXLStGDFA;
        Set.m_AimRight = AWkXRStGDFA;
        if (bLight) {
            Set.m_MoveStand = AWalkStGDFB_Light;
            Set.m_WaitStand = AWaitStPkFd;
        } else {
            Set.m_MoveStand = AWalkStGDFB;
            Set.m_WaitStand = AWaitGD;
        }
        break;
    case MOVE_StandWalkSearchStressed:
        if (bGunUp) {
            Set.m_AimLeft = AWkXLStGURR;
            Set.m_AimRight = AWkXRStGURR;
        } else {
            Set.m_AimLeft = AWkXLStGDFd;
            Set.m_AimRight = AWkXRStGDFd;
        }
        if (bLight) {
            if (bGunUp) {
                Set.m_MoveStand = AWalkGU_Light;
                Set.m_WaitStand = AWaitGU;
            } else {
                Set.m_MoveStand = AWalkGD_Light;
                Set.m_WaitStand = AWaitStPkFd;
            }
            Set.m_StandTurnLeftA = ATrnWStGDLA_Light;
            Set.m_StandTurnLeftB = ATrnWStGDLB_Light;
            Set.m_StandTurnLeftC = ATrnWStGDLC_Light;
            Set.m_StandTurnLeftD = ATrnWStGDLD_Light;
            Set.m_StandTurnRightA = ATrnWStGDRA_Light;
            Set.m_StandTurnRightB = ATrnWStGDRB_Light;
            Set.m_StandTurnRightC = ATrnWStGDRC_Light;
            Set.m_StandTurnRightD = ATrnWStGDRD_Light;
            Set.m_vStLRootPos = FVector(19.47f, 1.65f, -9.89f);
            Set.m_vStRRootPos = FVector(19.47f, 1.65f, -9.89f);
            Set.m_fStLWalkAnimStartPos = 0.469f;
            Set.m_fStRWalkAnimStartPos = 0.469f;
            Set.m_TurnOnSpotLeftA = ATrnOStGDLA_Light;
            Set.m_TurnOnSpotLeftB = ATrnOStGDLB_Light;
            Set.m_TurnOnSpotLeftC = ATrnOStGDLC_Light;
            Set.m_TurnOnSpotRightA = ATrnOStGDRA_Light;
            Set.m_TurnOnSpotRightB = ATrnOStGDRB_Light;
            Set.m_TurnOnSpotRightC = ATrnOStGDRC_Light;
        } else {
            UBOOL bCivilian = 0;
            if (((AEAIController *)Controller)->Pattern && ((AEAIController *)Controller)->Pattern->bIsCivilian) {
                bCivilian = 1;
            }
            if (bGunUp && !bCivilian) {
                Set.m_MoveStand = AWalkGU;
                Set.m_WaitStand = AWaitGU;
            } else {
                Set.m_MoveStand = AWalkGD;
                Set.m_WaitStand = AWaitGD;
            }
            Set.m_StandTurnLeftA = ATrnWStGDLA;
            Set.m_StandTurnLeftB = ATrnWStGDLB;
            Set.m_StandTurnLeftC = ATrnWStGDLC;
            Set.m_StandTurnLeftD = ATrnWStGDLD;
            Set.m_StandTurnRightA = ATrnWStGDRA;
            Set.m_StandTurnRightB = ATrnWStGDRB;
            Set.m_StandTurnRightC = ATrnWStGDRC;
            Set.m_StandTurnRightD = ATrnWStGDRD;
            Set.m_vStLRootPos = FVector(19.47f, 1.65f, -9.89f);
            Set.m_vStRRootPos = FVector(19.47f, 1.65f, -9.89f);
            Set.m_fStLWalkAnimStartPos = 0.469f;
            Set.m_fStRWalkAnimStartPos = 0.469f;
            Set.m_TurnOnSpotLeftA = ATrnOStGDLA;
            Set.m_TurnOnSpotLeftB = ATrnOStGDLB;
            Set.m_TurnOnSpotLeftC = ATrnOStGDLC;
            Set.m_TurnOnSpotRightA = ATrnOStGDRA;
            Set.m_TurnOnSpotRightB = ATrnOStGDRB;
            Set.m_TurnOnSpotRightC = ATrnOStGDRC;
        }
        break;
    case MOVE_StandWalkSearch:
        if (bGunUp) {
            Set.m_AimLeft = AWkXLStGURR;
            Set.m_AimRight = AWkXRStGURR;
        } else {
            Set.m_AimLeft = AWkXLStGDFd;
            Set.m_AimRight = AWkXRStGDFd;
        }
        if (bLight) {
            Set.m_WaitStand = ARelax;
            if (bGunUp) {
                Set.m_MoveStand = AWalkGU_Light;
            } else {
                Set.m_MoveStand = AWalkStNmRR_Light;
            }
            Set.m_StandTurnRightA = ATrnWStNmRA_Light;
            Set.m_StandTurnRightB = ATrnWStNmRB_Light;
            Set.m_StandTurnRightC = ATrnWStNmRC_Light;
            Set.m_StandTurnRightD = ATrnWStNmRD_Light;
            Set.m_StandTurnLeftA = ATrnWStNmLA_Light;
            Set.m_StandTurnLeftB = ATrnWStNmLB_Light;
            Set.m_StandTurnLeftC = ATrnWStNmLC_Light;
            Set.m_StandTurnLeftD = ATrnWStNmLD_Light;
            Set.m_vStLRootPos = FVector(3.37f, 1.9f, 0.06f);
            Set.m_vStRRootPos = FVector(3.37f, 1.9f, 0.06f);
            Set.m_fStLWalkAnimStartPos = 0.474f;
            Set.m_fStRWalkAnimStartPos = 0.474f;
            Set.m_TurnOnSpotLeftA = ATrnOStNmLA_Light;
            Set.m_TurnOnSpotLeftB = ATrnOStNmLB_Light;
            Set.m_TurnOnSpotLeftC = ATrnOStNmLC_Light;
            Set.m_TurnOnSpotRightA = ATrnOStNmRA_Light;
            Set.m_TurnOnSpotRightB = ATrnOStNmRB_Light;
            Set.m_TurnOnSpotRightC = ATrnOStNmRC_Light;
        } else {
            Set.m_WaitStand = ARelax;
            if (bGunUp) {
                Set.m_MoveStand = AWalkGU;
            } else {
                Set.m_MoveStand = AWalkStNmRR;
            }
            Set.m_StandTurnRightA = ATrnWStNmRA;
            Set.m_StandTurnRightB = ATrnWStNmRB;
            Set.m_StandTurnRightC = ATrnWStNmRC;
            Set.m_StandTurnLeftA = ATrnWStNmLA;
            Set.m_StandTurnLeftB = ATrnWStNmLB;
            Set.m_StandTurnLeftC = ATrnWStNmLC;
            Set.m_StandTurnLeftD = ATrnWStNmLD;
            Set.m_StandTurnRightD = ATrnWStNmRD;
            Set.m_vStLRootPos = FVector(5.6f, 2.0f, -0.37f);
            Set.m_vStRRootPos = FVector(5.6f, 2.0f, -0.37f);
            Set.m_fStLWalkAnimStartPos = 0.474f;
            Set.m_fStRWalkAnimStartPos = 0.474f;
            Set.m_TurnOnSpotLeftA = ATrnOStNmLA;
            Set.m_TurnOnSpotLeftB = ATrnOStNmLB;
            Set.m_TurnOnSpotLeftC = ATrnOStNmLC;
            Set.m_TurnOnSpotRightA = ATrnOStNmRA;
            Set.m_TurnOnSpotRightB = ATrnOStNmRB;
            Set.m_TurnOnSpotRightC = ATrnOStNmRC;
        }
        break;
    case MOVE_CrouchWalk:
        Set.m_AimLeft = AWkXLCrGDFd;
        Set.m_AimRight = AWkXRCrGDFd;
        if (bLight) {
            if (!bGunUp) {
                Set.m_WaitCrouch = APeekCrGDFd;
                Set.m_MoveCrouch = AWalkCrouchGD_Light;
            } else {
                Set.m_WaitCrouch = AWaitCrouchGU;
                Set.m_MoveCrouch = AWalkCrouchGU;
            }
        } else {
            if (bGunUp) {
                Set.m_WaitCrouch = AWaitCrouchGU;
                Set.m_MoveCrouch = AWalkCrouchGU;
            } else {
                Set.m_WaitCrouch = AWaitCrouchGD;
                Set.m_MoveCrouch = AWalkCrouchGD;
            }
        }
        break;
    case MOVE_CrouchJog:
        if (bLight) {
            if (bGunUp) {
                Set.m_MoveCrouch = AJoggCrouchGU;
                Set.m_WaitCrouch = AWaitCrouchGU;
            } else {
                Set.m_MoveCrouch = AJoggCrouchGD;
                Set.m_WaitCrouch = APeekCrGDFd;
            }
        } else {
            if (bGunUp) {
                Set.m_MoveCrouch = AJoggCrouchGU;
                Set.m_WaitCrouch = AWaitCrouchGU;
            } else {
                Set.m_MoveCrouch = AJoggCrouchGD;
                Set.m_WaitCrouch = AWaitCrouchGD;
            }
        }
        break;
    }

    if (MoveFlag != MOVE_CrouchJog && MoveFlag != MOVE_CrouchWalk)
        Set.m_fMoveStandSpeed = GetMoveSpeed(MoveFlag);
    else
        Set.m_fMoveCrouchSpeed = GetMoveSpeed(MoveFlag);
}

// AEAIPawn::GetMoveSpeed (0x318aa0) -- the speed of a way to move, as the animations have it.
FLOAT AEAIPawn::GetMoveSpeed(INT MoveFlag)
{
    switch (MoveFlag) {
    case MOVE_StandWalk:
    case MOVE_StandWalkSearch:
        if (WeaponHandedness < 2)
            return 103.0f;
        return 126.52f;
    case MOVE_CombatFastJog:
        return 548.0f;
    case MOVE_CombatSlowJog:
        if (!bGunUp)
            return 149.33f;
    case MOVE_StandJog:
        return 278.609f;
    case MOVE_CrouchWalk:
        return 82.0f;
    case MOVE_CrouchJog:
        return 206.0f;
    case MOVE_StandWalkSlow:
        return 40.533333f;
    case MOVE_StandWalkSearchStressed:
        if (WeaponHandedness == 0) {
            if (((AEAIController *)Controller)->Pattern && ((AEAIController *)Controller)->Pattern->bIsCivilian)
                return 126.52f;
            return 49.4352f;
        }
        return 76.7f;
    case MOVE_SearchApproach:
    case MOVE_SearchApproachStressed:
        if (((AEAIController *)Controller)->Pattern && ((AEAIController *)Controller)->Pattern->bIsCivilian)
            return 30.0f;
        return 30.483f;
    }
    return GroundSpeed;
}
