// global_mission_manager_methods.cpp -- UEGlobalMissionManager: what one player learns the others
// learn as well
#include "../../object/class.h"
#include "../../actor/controllers.h"
#include "../player/echelon_player_controller.h"
#include "global_mission_manager.h"
#include "mission_manager.h"

// UEGlobalMissionManager::ObjectiveRemove: ends an objective for the other players. The name is
// invented.
void UEGlobalMissionManager::ObjectiveRemove(APlayerController *Source,
    const FsPSObjective &Objective)
{
    if (Objective.ObjectiveRule != PSOT_Objective_Everyone)
        return;
    for (INT i = 0; i < playerList.Num(); i++) {
        AEPlayerController *Player = (AEPlayerController *)playerList(i);
        if (Player != Source) {
            for (INT j = 0; j < Player->MISSION->Objectives.Num(); j++) {
                FsPSObjective &Known = Player->MISSION->Objectives(j);
                if (Known.ID == Objective.ID) {
                    Player->MISSION->m_bObjectivesChanged = 1;
                    Player->VirtualSlot184(11, 0, 0);
                    Known.ObjectiveStatus = Objective.ObjectiveStatus;
                    break;
                }
            }
        }
    }
}

// UEGlobalMissionManager::AddPlayer: a player takes part.
void UEGlobalMissionManager::AddPlayer(APlayerController *Player)
{
    playerList.AddItem(Player);
}

// UEGlobalMissionManager::RemovePlayer: forgets a player.
void UEGlobalMissionManager::RemovePlayer(APlayerController *Player)
{
    playerList.RemoveItem(Player);
}

// UEGlobalMissionManager::ObjectiveAdd: gives an objective to the other players. The name is
// invented.
void UEGlobalMissionManager::ObjectiveAdd(APlayerController *Source, const FsPSObjective &Objective)
{
    if (Objective.ObjectiveRule != PSOT_Objective_Everyone)
        return;
    for (INT i = 0; i < playerList.Num(); i++) {
        if (playerList(i) != Source) {
            ((AEPlayerController *)playerList(i))->MISSION->m_bObjectivesChanged = 1;
            playerList(i)->VirtualSlot184(11, 0, 0);
            TArray<FsPSObjective> &Objectives =
                ((AEPlayerController *)playerList(i))->MISSION->Objectives;
            Objectives(Objectives.AddZeroed()) = Objective;
        }
    }
}

// UEGlobalMissionManager::AddNote: gives a note to the other players. The name is invented.
void UEGlobalMissionManager::AddNote(APlayerController *Source, const FstNoteInfo &Note)
{
    for (INT i = 0; i < playerList.Num(); i++) {
        if (playerList(i) != Source) {
            ((AEPlayerController *)playerList(i))->MISSION->m_bNotesChanged = 1;
            playerList(i)->VirtualSlot184(13, 0, 0);
            TArray<FstNoteInfo> &Notes = ((AEPlayerController *)playerList(i))->MISSION->Notes;
            Notes(Notes.AddZeroed()) = Note;
        }
    }
}

// UEGlobalMissionManager::AddDocument: gives a document to the other players. The name is invented.
void UEGlobalMissionManager::AddDocument(APlayerController *Source, const FSDOCUMENT &Document)
{
    for (INT i = 0; i < playerList.Num(); i++) {
        if (playerList(i) != Source) {
            TArray<FSDOCUMENT> &Documents =
                ((AEPlayerController *)playerList(i))->MISSION->m_arrDocuments;
            Documents(Documents.AddZeroed()) = Document;
        }
    }
}
