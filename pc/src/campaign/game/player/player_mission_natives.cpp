// player_mission_natives.cpp -- script natives of AEPlayerController that hand texts to the mission
// Their names, numbers and parameters come from the retail script packages.

#include "../../script/script_params.h"
#include "../mission/mission_manager.h"
#include "echelon_player_controller.h"

// AEPlayerController::execAddNote (0x2cca40) -- script native 1293. Adds a note to the mission.
void AEPlayerController::execAddNote(FFrame &Stack, void *const Result)
{
    P_GET_STR(Package);
    P_GET_STR(Section);
    P_GET_STR(Key);
    P_FINISH;

    if (MISSION)
        MISSION->AddNote(Package, Section, Key);
}

// AEPlayerController::execAddDocument (0x2ccc00) -- script native 1294. Adds a document to the mission.
void AEPlayerController::execAddDocument(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Type);
    P_GET_OBJECT(UObject, Content);
    P_GET_STR(From);
    P_GET_STR(Title);
    P_FINISH;

    if (MISSION)
        MISSION->AddDocument((EDOCUMENTTYPE)Type, Content, From, Title);
}
