// interaction_commands.cpp -- the console commands of the interactions and the travel of their master
#include "interaction_views.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/feedback_context.h"

// UInteractionMaster::execTravel: native function Travel(string URL)
void CInteractionMasterNatives::execTravel(FFrame &Stack, void *const Result)
{
    P_GET_STR(URL);
    P_FINISH;
    check(Client);
    if (Client && Client->Viewports.Num()) {
        Client->Viewports(0)->TravelURL = URL;
        Client->Viewports(0)->TravelType = 0;
        Client->Viewports(0)->bTravelItems = 0;
    }
}

// UInteraction::ConsoleCommand: hands a console command to the master, with the log of the player
UBOOL CInteractionNatives::ConsoleCommand(FString S)
{
    if (!IMaster) {
        GWarn->Logf(L"Attempt to execute a console command through an Interaction that is without a master");
        return 0;
    }
    if (ViewportOwner)
        return ((CInteractionMasterNatives *)IMaster)->Exec(*S, *(FOutputDevice *)(UViewport *)ViewportOwner);
    return ((CInteractionMasterNatives *)IMaster)->Exec(*S, *(FOutputDevice *)IMaster->Client->Viewports(0));
}
