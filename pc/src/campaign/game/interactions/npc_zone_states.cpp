// npc_zone_states.cpp -- AENpcZoneInteraction::EnteredState
// The name comes from the C++ block of the class in the scripts.

#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../sound/audio_subsystem.h"
#include "../ai/pattern.h"
#include "../player/echelon_player_controller.h"
#include "npc_zone_interaction.h"

// Invented: the sound system that an actor's level plays through.
static inline UAudioSubsystem *GetAudio(AActor *Actor)
{
    return Actor->XLevel->Engine->Audio;
}

// AENpcZoneInteraction::EnteredState (0x303380) -- what changes with the new state: whether the character can be grabbed,
// how big the room is in which he can be reached and whether he talks.
void AENpcZoneInteraction::EnteredState(const eNpcInteractionState &newState)
{
    eInteractionState = newState;
    switch (eInteractionState) {
    case eNpcInt_ReadyToGrab:
        bIsNPCGrabInteract = 1;
        SetStandingSize();
        SetPriority(100);
        break;
    case eNpcInt_ReadyToTalk:
        bIsNPCGrabInteract = 0;
        SetStandingSize();
        break;
    case eNpcInt_Talking:
        bIsNPCGrabInteract = 0;
        Speech->Start();
        break;
    case eNpcInt_Disabled:
        bIsNPCGrabInteract = 0;
        SetCollision(0);
        break;
    case eNpcInt_Inert:
        bIsNPCGrabInteract = 0;
        if (Speech) {
            Speech->CurrConvType = 0;
            if (GetAudio(this))
                GetAudio(this)->NotifyAudioEndConversation(Speech);
            Speech = 0;
        }
        if (EPC)
            AEInteractObject::PostInteract(EPC);
        eventResetInert();
        SetPriority(1000000);
        break;
    }
}
