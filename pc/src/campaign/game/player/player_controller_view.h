// player_controller_view.h -- what the sources of the player's moves need beside echelon_player_controller.h
#ifndef CAMPAIGN_GAME_PLAYER_PLAYER_CONTROLLER_VIEW_H
#define CAMPAIGN_GAME_PLAYER_PLAYER_CONTROLLER_VIEW_H

#include "../../engine/engine.h"
#include "../../engine/game_info_class.h"
#include "../../engine/geo_element.h"
#include "../../engine/viewport.h"
#include "../../input/interactions.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../camera/player_cam.h"
#include "../mission/echelon_game_info.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_player_controller.h"

// VIEW: part of AEPawn, to be joined with ../pawn/echelon_pawn.h. The names are invented.
class AEPawnExtentView : public AEPawn {
public:
    // The size of the standing pawn as a box
    FVector GetStandExtent() const { return FVector(StandRadius, StandRadius, StandHeight); }
    // The size of the crouching pawn as a box (0x2bd580)
    FVector GetCrouchExtent() const { return FVector(CrouchRadius, CrouchRadius, CrouchHeight); }
};

// VIEW: part of USCMagmaInteraction, to be joined with menus/magma_interaction.h. The names are those of its C++ block.
class UMenuInteractionView : public UInteraction {
public:
    virtual UBOOL Load(UEngine *pEngine);                   // 24
    virtual UBOOL UnLoad();
    virtual UBOOL Save();
    virtual UBOOL Reload();
    virtual UBOOL Travel();                                 // 28
    virtual UBOOL Fullscreen(bool bFullscreen);
    virtual UBOOL IsFullScreen();
    virtual void BlurView(bool bBlur);
    virtual UBOOL IsPendingOperation(APlayerController *pDestController);   // 32
    virtual UBOOL CanPause();
    virtual UBOOL CanSave();
    virtual UBOOL CanLoad();
    // The compiler gives the last one of two functions with the same name the first slot.
    virtual void ThrowMenuEvent(INT eEvent, INT iParam1 = 0, INT iParam2 = 0);      // 37
    virtual void ThrowMenuEvent(APlayerController *pDestController, INT eEvent, INT iParam1 = 0, INT iParam2 = 0);  // 36
};

// VIEW: Engine.ERumble, of which only the script event is used here.
class URumbleView : public UObject {
public:
    void eventReset() { ProcessEvent(FindFunctionChecked(ENGINE_Reset), 0); }
};

// VIEW: part of AEPlayerController, to be joined with echelon_player_controller.h. Names without a script native of the
// same name are invented.
class AEPlayerControllerView : public AEPlayerController {
public:
    UMenuInteractionView *GetMenu() const
    {
        return Player ? (UMenuInteractionView *)((UViewport *)Player)->MenuInteraction : 0;
    }
    UBOOL IsPendingOperation();                             // 0x2bd150
    bool ThrowMenuEvent(INT eEvent, INT iParam1, INT iParam2);      // 0x2bcdc0, slot 184
    void ResetAllRumble();                                  // 0x2c3010
    UBOOL PauseGame(UBOOL bPause);                          // 0x2c3170
    UBOOL ShouldRenderPawn(AActor *Viewer);                    // 0x2c1f40, slot 167
    // Looks for the two walls of a split jump beside Offset (0x2bf670).
    UBOOL FindSplitWalls(FRotator &orientationEnd, FVector &locationEnd, const FVector &Offset);
    UBOOL CanSplitJump();                                   // 0x2ca8e0
    UBOOL CanSkipObstacle();                                // 0x2c0880
};

#endif // CAMPAIGN_GAME_PLAYER_PLAYER_CONTROLLER_VIEW_H
