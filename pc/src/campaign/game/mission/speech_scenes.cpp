// speech_scenes.cpp -- AESpeechDispatcher: who may start which talk
#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../interactions/npc_zone_interaction.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_level_info.h"
#include "speech_dispatcher.h"

// AESpeechDispatcher::PreBeginPlay: makes itself known to everybody who may speak. The C++ block of the script
// class declares it.
void AESpeechDispatcher::PreBeginPlay()
{
    AActor::PreBeginPlay();
    if (!Speechers.Num())
        return;
    for (INT i = 0; i < Speechers.Num(); i++) {
        if (Speechers(i))
            Speechers(i)->SpeechDispatcher = this;
    }
}

// AESpeechDispatcher::GetSpeech: finds the next talk of a kind, and lets the others know that it is taken. The C++
// block of the script class declares it.
void AESpeechDispatcher::GetSpeech(AEPawn *npc, const eSpeechType &type, AEPattern **speech)
{
    AEchelonLevelInfo *LevelInfo = (AEchelonLevelInfo *)Level;
    for (INT i = 0; i < SpeechInfos.Num(); i++) {
        FstSpeechInfo *Info = &SpeechInfos(i);
        if (Info && !Info->bDispatched && Info->SpeechClass
            && (Info->SpeechType == eSPEECH_Both || type == Info->SpeechType)) {
            for (INT j = 0; j < LevelInfo->Patterns.Num(); j++) {
                if (LevelInfo->Patterns(j).P_Class == Info->SpeechClass)
                    *speech = (AEPattern *)LevelInfo->Patterns(j).ScriptedPattern;
            }
            Info->bDispatched = 1;
            break;
        }
    }
    for (INT k = 0; k < Speechers.Num(); k++) {
        AEPawn *Speaker = Speechers(k);
        if (Speaker && Speaker != npc && Speaker->Interaction)
            ((AENpcZoneInteraction *)Speaker->Interaction)->RefreshState();
    }
}

// AESpeechDispatcher::ReplaceActorWithNewActor: lets one character speak for another. The C++ block of the script
// class declares it.
void AESpeechDispatcher::ReplaceActorWithNewActor(AActor *Actor, AActor *NewActor)
{
    for (INT i = 0; i < Speechers.Num(); i++) {
        if (Speechers(i) == Actor)
            Speechers(i) = (AEPawn *)NewActor;
    }
}
