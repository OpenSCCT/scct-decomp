// spy_hud_coop_prompt.cpp -- the spy's HUD page: the prompt for a cooperative move

#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../game/pawn/pawn_collision_math.h"
#include "../game/pawn/pawn_action_events.h"
#include "../game/mission/persistent_data.h"

enum { PHYS_Walking = 1, PHYS_Ledge = 9 };

// HideCoopMove
static __forceinline void HideCoopMove(MgmArea *Area)
{
    if (Area->Visible)
        Area->SetVisible(0, 1);
}

// SpyHud::ShowCoopMove
__forceinline void SpyHud::ShowCoopMove(INT Slot)
{
    if (!CoopMove[Slot]->Visible) {
        CoopMove[Slot]->SetVisible(1, 1);
        CoopButton[Slot]->Visible = 0;
        CoopMove[Slot]->SetFrame(0, 1);
        CoopMove[Slot]->SetPlaying(1);
    }
}

// SpyHud::UpdateCoopMove
void SpyHud::UpdateCoopMove()
{
    const FLOAT HoistOffsetZ = 296.7f;
    if (Controller->IsInState(NAME_s_Hack_Use) || Controller->IsInState(NAME_s_Computer_Use)) {
        HideCoopMove(CoopMove[0]);
        HideCoopMove(CoopMove[1]);
        HideCoopMove(CoopMove[2]);
        HideCoopMove(CoopMove[3]);
        return;
    }

    INT Tutorial, Team;
    if (GetMgmPersistentData()->eventCurLevelIsTutorial(Tutorial, Team)) {
        HideCoopMove(CoopMove[0]);
        HideCoopMove(CoopMove[1]);
        HideCoopMove(CoopMove[2]);
        return;
    }

    if (static_cast<ASBasePawn *>(Pawn)->bReadyForShortLadder ||
        static_cast<ASBasePawn *>(Pawn)->bReadyForHoistClimb) {
        HideCoopMove(CoopMove[0]);
        HideCoopMove(CoopMove[1]);
        HideCoopMove(CoopMove[2]);
        HideCoopMove(CoopMove[3]);
        return;
    }

    AActor *Mate;
    switch (Controller->CheckIfCanInteractWithMate(Mate, 1)) {
    case 0: {
        HideCoopMove(CoopMove[1]);
        HideCoopMove(CoopMove[3]);
        FVector Location, Direction, ZipP1, ZipP2;
        if (Pawn->Physics == PHYS_Walking &&
            static_cast<ASBasePawn *>(Pawn)->CheckIfCanStartSHL(Location, Direction, ZipP1, ZipP2, 0)) {
            ShowCoopMove(0);
        } else if (Pawn->Physics == PHYS_Ledge &&
            static_cast<ASBasePawn *>(Pawn)->FindHoistClimbType(0, Pawn->Location - HoistOffsetZ * *GMath_UnitZ.Vector,
                                                               -Pawn->Rotation.Vector(), 0, 0) > 0) {
            ShowCoopMove(2);
        } else {
            HideCoopMove(CoopMove[0]);
            HideCoopMove(CoopMove[2]);
        }
        break;
    }
    case 1:
        ShowCoopMove(1);
        HideCoopMove(CoopMove[0]);
        HideCoopMove(CoopMove[2]);
        HideCoopMove(CoopMove[3]);
        break;
    case 3:
        ShowCoopMove(3);
        HideCoopMove(CoopMove[0]);
        HideCoopMove(CoopMove[2]);
        HideCoopMove(CoopMove[1]);
        break;
    default:
        HideCoopMove(CoopMove[0]);
        HideCoopMove(CoopMove[1]);
        break;
    }
}
