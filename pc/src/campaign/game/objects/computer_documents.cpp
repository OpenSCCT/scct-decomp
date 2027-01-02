// computer_documents.cpp -- what a computer offers that goes into the player's notes, and its triggers
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../sound/audio_subsystem.h"
#include "../mission/mission_manager.h"
#include "../player/echelon_player_controller.h"
#include "computer_email.h"
#include "computer_image.h"
#include "computer_music.h"
#include "computer_trigger.h"
#include "trigger_event_call.h"

// UComputerEmail::Access: overrides the virtual function in slot 25. The player has read the letter.
UBOOL UComputerEmail::Access(AEPlayerController *epc)
{
    m_bAccessed = 1;
    if (epc && epc->MISSION)
        epc->MISSION->AddDocument(EDOCTYPEEMAIL, this, EmailFrom, AccessName);
    return 1;
}

// UComputerImage::Access: overrides the virtual function in slot 25. Shows the next picture.
UBOOL UComputerImage::Access(AEPlayerController *epc)
{
    m_bAccessed = 1;
    if (Images.Num() == 0)
        return 0;
    ImageIdx++;
    if (ImageIdx >= Images.Num())
        ImageIdx = 0;
    if (epc && epc->MISSION)
        epc->MISSION->AddDocument(EDOCTYPEIMAGE, this, AccessName, AccessName);
    return 1;
}

// UComputerMusic::Access: overrides the virtual function in slot 25. Plays the next piece of music.
UBOOL UComputerMusic::Access(AEPlayerController *epc)
{
    m_bAccessed = 1;
    if (Musics.Num() == 0)
        return 0;
    MusicIdx++;
    if (MusicIdx >= Musics.Num())
        MusicIdx = 0;
    if (epc && epc->GetLevel()->Engine->Audio
        && epc->GetLevel()->Engine->Audio->IsPlaying(epc, Musics(MusicIdx)))
        epc->GetLevel()->Engine->Audio->StopSound(epc, Musics(MusicIdx), 0, 0);
    epc->PlayActorSound(Musics(MusicIdx), 3, 0, 0, 0, 0);
    if (epc && epc->MISSION)
        epc->MISSION->AddDocument(EDOCTYPESOUND, this, AccessName, AccessName);
    return 1;
}

// UComputerTrigger::Access: overrides the virtual function in slot 25. Sets off everything it is linked to.
UBOOL UComputerTrigger::Access(AEPlayerController *epc)
{
    m_bAccessed = 1;
    for (INT i = 0; i < TriggeredActors.Num(); i++) {
        if (TriggeredActors(i))
            ((AActorTriggerEvent *)TriggeredActors(i))->TriggerOutside(Owner, epc->Pawn, TriggeredEvent);
    }
    return 1;
}
