// coop_player_controller.h -- AECoopPlayerController
#ifndef CAMPAIGN_GAME_PLAYER_COOP_PLAYER_CONTROLLER_H
#define CAMPAIGN_GAME_PLAYER_COOP_PLAYER_CONTROLLER_H

#include "echelon_player_controller.h"
#include "../event_names.h"

class AEInventoryItem;
class AECoopAltCommSync;
class AECoopHoistDyn;
class AECoopInteractDispatch;
class AECoopScaleBackFlip;
class AECoopScaleBase;
class AECoopShareViewInteraction;
class AECoopSuccessVolume;
class AECoopTomoeBase;
class AEGameplayObject;
class AEInteractObject;

// Echelon.ECoopPlayerController: 0x9c0 bytes
class AECoopPlayerController : public AEPlayerController {
public:
    FVector m_tmpMultiVect;
    FRotator m_tmpMultiRot;
    AECoopShareViewInteraction *ShareViewInteraction;
    AECoopScaleBase *DynScaleInteraction;
    AECoopHoistDyn *DynHoistInteraction;
    AECoopTomoeBase *DynTomoeInteraction;
    AECoopScaleBackFlip *DynBackFlipInteraction;
    AECoopInteractDispatch *InteractionDispatcher;
    AECoopSuccessVolume *SuccessVolume;
    AECoopAltCommSync *AltCommSyncInteraction;
    DWORD bBarksIssued : 1;
    DWORD bLeftTriggerPressed : 1;
    DWORD m_bCoopActionAvailable : 1;
    DWORD bAltFirePressed : 1;
    DWORD bBalancing : 1;
    DWORD ActionAborted : 1;
    DWORD Initiator : 1;
    DWORD bInCoopTransition : 1;
    DWORD bLeftLimitReached : 1;
    DWORD bRightLimitReached : 1;
    DWORD bUpLimitReached : 1;
    DWORD bDownLimitReached : 1;
    DWORD bCoopActionKeyPressed : 1;
    DWORD bFromTargeting : 1;
    DWORD bPerformingSecondInteraction : 1;
    DWORD bViewSharing : 1;
    DWORD bCloseInteractionPending : 1;
    DWORD bRappelInitiatedFromTop : 1;
    DWORD bSecondaryInSlaveState : 1;
    AEInteractObject *SecondInteraction;
    DWORD bAcceptHeadSetCmd : 1;
    AEGameplayObject *ViewSharingCam;
    INT ViewSharingMode;
    FLOAT BalanceFactor;
    FLOAT BalancingBlendTime;
    FVector HangOverCameraOffset;
    FRotator HangOverCameraRotation;
    INT HangOverCameraSpeed;
    INT BoostAcceleration;

    virtual ~AECoopPlayerController() { ConditionalDestroy(); }

    UBOOL IsValidCoopInteract(eDynCoopMoves action, UBOOL primary);
    UBOOL IsCoopActionAvailable();
    UBOOL IsCoopActionPossible();
    void GetBestElevationLocation(FVector *location, FRotator *rotation, UBOOL boost);
    void CalculatedDestination(FVector HitLocation, FVector HitNormal, FVector *location,
        FRotator *rotation);

    void execGetBestElevationLocation(FFrame &Stack, void *const Result);
    void execGetClosestFoldPoint(FFrame &Stack, void *const Result);
    void execIsValidCoopInteract(FFrame &Stack, void *const Result);
    void execComputePreferredLocation(FFrame &Stack, void *const Result);
    void execAvailableCoopInteract(FFrame &Stack, void *const Result);
    void execSetClosestFoldPoint(FFrame &Stack, void *const Result);
    void execSetCenterFoldPoint(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventExitFromContextualAction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ExitFromContextualAction), 0);
    }
    UBOOL eventIsPossibleContextualAction()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsPossibleContextualAction), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventPerformingContextualInteract()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_PerformingContextualInteract), &Parms);
        return Parms.ReturnValue;
    }
    void eventEndMission(UBOOL bMissionComplete, INT iFailureType)
    {
        struct {
            UBOOL bMissionComplete;
            INT iFailureType;
        } Parms;
        Parms.bMissionComplete = bMissionComplete;
        Parms.iFailureType = iFailureType;
        ProcessEvent(FindFunctionChecked(ECHELON_EndMission), &Parms);
    }
    UBOOL eventPerformingCoopInteract(BYTE Action)
    {
        struct {
            BYTE Action;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.Action = Action;
        ProcessEvent(FindFunctionChecked(ECHELON_PerformingCoopInteract), &Parms);
        return Parms.ReturnValue;
    }
    void eventAcquireObject(AEInventoryItem *Item)
    {
        struct {
            AEInventoryItem *Item;
        } Parms;
        Parms.Item = Item;
        ProcessEvent(FindFunctionChecked(ECHELON_AcquireObject), &Parms);
    }
    void eventEnableViewSharingInteraction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_EnableViewSharingInteraction), 0);
    }
    UBOOL eventPerformWalkCoopAction()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_PerformWalkCoopAction), &Parms);
        return Parms.ReturnValue;
    }
    void eventRemoveViewSharingInteraction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_RemoveViewSharingInteraction), 0);
    }
    UBOOL eventIsValidContextualAction()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsValidContextualAction), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(AECoopPlayerController, L"Echelon")
};

#endif // CAMPAIGN_GAME_PLAYER_COOP_PLAYER_CONTROLLER_H
