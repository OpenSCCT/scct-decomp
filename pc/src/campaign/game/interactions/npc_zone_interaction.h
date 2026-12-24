// npc_zone_interaction.h -- AENpcZoneInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_NPC_ZONE_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_NPC_ZONE_INTERACTION_H

#include "interact_object.h"
#include "../mission/speech_dispatcher.h"
#include "../event_names.h"

class AController;
class AEPattern;
class AEPawn;
class AEPlayerController;
class APawn;
class APlayerController;

enum eNpcInteractionState {
    eNpcInt_ReadyToGrab,
    eNpcInt_ReadyToTalk,
    eNpcInt_Talking,
    eNpcInt_Disabled,
    eNpcInt_Inert,
};

// Echelon.ENpcZoneInteraction: 0x2d8 bytes, 175 virtual functions
class AENpcZoneInteraction : public AEInteractObject {
public:
    AEPawn *npc;
    AEPlayerController *EPC;
    BYTE eInteractionState;  // eNpcInteractionState
    AEPattern *Speech;

    virtual ~AENpcZoneInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    void RefreshState();
    FName GetValidState(const UBOOL &bByPassGrabCheck = 0) const;
    UBOOL HasSpeech(const eSpeechType &type) const;
    void SetStandingSize();
    void EnteredState(const eNpcInteractionState &newState);

    // Functions that scripts call.
    void execEnteredState(FFrame &Stack, void *const Result);
    void execSpeechEnded(FFrame &Stack, void *const Result);
    void execNpcGrabbed(FFrame &Stack, void *const Result);
    void execRelease(FFrame &Stack, void *const Result);
    void execHasSpeech(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventResetInert()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ResetInert), 0);
    }

    DECLARE_LAZY_CLASS_IN(AENpcZoneInteraction, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_NPC_ZONE_INTERACTION_H
