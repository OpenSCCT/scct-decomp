// computer_system_use.cpp -- AEComputerSystem: how a computer is reached from afar, and what it stops
#include "../../engine/client.h"
#include "../../engine/engine.h"
#include "../../engine/viewport.h"
#include "../../level/level.h"
#include "../../script/script_frame.h"
#include "../../sound/audio_subsystem.h"
#include "../../actor/controllers.h"
#include "../interactions/computer_interaction.h"
#include "../player/echelon_player_controller.h"
#include "computer_system.h"
#include "destructed_event_call.h"

// AEComputerSystem::EEVed: overrides the virtual function in slot 141. Remote access uses the computer.
void AEComputerSystem::EEVed(const eEEVActions &action, APlayerController *epc)
{
    if (action == eEEVActions_RemoteAccess)
        Interaction->InitInteract(epc, 0);
    else
        AEGameplayObject::EEVed(action, epc);
}

// AEComputerSystem::EEVAborted: overrides the virtual function in slot 176. Ends the use of the computer.
void AEComputerSystem::EEVAborted(APlayerController *epc)
{
    AEGameplayObject::EEVAborted(epc);
    if (epc && epc->Interaction && epc->Interaction == Interaction) {
        epc->VirtualSlot184(8, 0, 0);
        if (epc->Interaction)
            epc->Interaction->PostInteract(epc);
    }
}

// AEComputerSystem::Hacked: overrides the virtual function in slot 177. A successful hack opens the secure part.
void AEComputerSystem::Hacked(const eGOMsgEvent &event, AEPlayerController *hacker)
{
    AEGameplayObject::Hacked(event, hacker);
    if (event == 6)
        bSecureAccessUnlocked = 1;
}

// AEComputerSystem::ReplaceActorWithNewActor: overrides the virtual function in slot 100.
void AEComputerSystem::ReplaceActorWithNewActor(AActor *Actor, AActor *NewActor)
{
    if (keyboard == Actor)
        keyboard = (AEGameplayObject *)NewActor;
}

// AEComputerSystem::execStopMusics: script native. Stops the music that the first player hears.
void AEComputerSystem::execStopMusics(FFrame &Stack, void *const Result)
{
    P_FINISH;
    if (GetLevel()->Engine->Audio)
        GetLevel()->Engine->Audio->VirtualSlot37(
            (AActor *)GetLevel()->Engine->Client->Viewports(0)->InputSelector->GetFirstController(), 0, 0, 0.0f, 0);
}

// AEComputerSystem::Destructed: overrides the virtual function in slot 171. Ends the hack of the player who uses it.
void AEComputerSystem::Destructed()
{
    AEComputerInteraction *Use = Cast<AEComputerInteraction>(Interaction);
    if (Use && Use->EPC && !Use->EPC->AbortHacking(this))
        Use->PostInteract(Use->EPC);
    ((AEGameplayObjectDestructedEvent *)this)->DestructedOutside();
}
