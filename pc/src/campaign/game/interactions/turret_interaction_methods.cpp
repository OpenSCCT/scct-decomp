// turret_interaction_methods.cpp -- AETurretInteraction: the console that switches or hacks a
// turret
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../core/app_text.h"
#include "../ai/ai_manager.h"
#include "../mission/echelon_level_info.h"
#include "../objects/changed_actor_manager.h"
#include "../objects/turret.h"
#include "../objects/turret_console.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "turret_interaction.h"

// AETurretInteraction::InitInteract: overrides the function of AEInteractObject. Action 99 hacks
// the console.
void AETurretInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    AEInteractObject::InitInteract(EPC, actionIdx);
    EPC->Interaction = this;
    if (actionIdx == 99) {
        ((AEchelonLevelInfo *)Level)->GetHackingInstance(EPC, TurretConsole, 0);
        return;
    }
    MyActionType = actionIdx;
    static FName s_Keyboard(L"s_Keyboard", FNAME_Intrinsic);
    static FName s_Turret(L"Turret", FNAME_Intrinsic);
    if (EPC->bIsPlayer)
        EPC->JumpLabel = s_Turret;
    eventActorGotoState(EPC, s_Keyboard, NAME_None);
}

// AETurretInteraction::Interact: overrides the function of AEInteractObject. The player switches
// the turret or makes it tell friend from foe.
void AETurretInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    TurretConsole->eventTrigger(this, instigator->Pawn, NAME_None);
    static FName s_ConsoleToggle(L"CONSOLE_Toggle", FNAME_Intrinsic);
    switch (MyActionType) {
    case 0:
        TurretConsole->Turret->eventTrigger(this, instigator->Pawn, s_ConsoleToggle);
        break;
    case 1:
        TurretConsole->Turret->SensorDetectionType =
            TurretConsole->Turret->SensorDetectionType == SCAN_ChangedActorsAndPlayers
                ? SCAN_ChangedActorsAndPawns
                : SCAN_ChangedActorsAndPlayers;
        if (Level && ((AEchelonLevelInfo *)Level)->LevelAIManager
            && ((AEchelonLevelInfo *)Level)->LevelAIManager->ChangedActorManager)
            ((AEchelonLevelInfo *)Level)->LevelAIManager->ChangedActorManager->Subscribe(
                TurretConsole->Turret,
                (eScannedActorType)TurretConsole->Turret->SensorDetectionType,
                TurretConsole->Turret->SensorType == DETECT_Movement);
        break;
    }
}

// AETurretInteraction::GetDescription: overrides the function of AEInteractObject.
void AETurretInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"TurretActDeact", L"Localization\\HUD", 0, 0, 1),
        0);
    if (TurretConsole->eHackingLevel)
        AddAction(actions, Localize(L"Interaction", L"TurretHack", L"Localization\\HUD", 0, 0, 1),
            99);
    else
    {
        AESensor *Sensor = TurretConsole->Turret;
        AddAction(actions, Localize(L"Interaction",
            Sensor->SensorDetectionType == SCAN_ChangedActorsAndPawns
            ? L"TurretIFFOn" : L"TurretIFFOff", L"Localization\\HUD", 0, 0, 1), 1);
    }
}
