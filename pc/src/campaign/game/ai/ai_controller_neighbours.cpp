// ai_controller_neighbours.cpp -- AEAIController collects the controllers near it
#include "../../actor/level_infos.h"
#include "../../core/compiled_out_check.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../pawn/echelon_pawn.h"
#include "ai_controller_action_views.h"

// AEAIController::FindCloseControllers (0x2bb1e0) -- lists the other controllers within 700 units whose pawns stand in
// this zone or in one that is connected with it. The name is invented, the list is aoCloseControllers.
void AEAIControllerView::FindCloseControllers()
{
    aoCloseControllers.Empty();
    for (AController *Controller = Level->ControllerList; Controller; Controller = Controller->nextController) {
        check(Controller);
        AEAIController *Other = Cast<AEAIController>(Controller);
        if (Other && Other != this
            && (EPawn->Region.Zone == Other->EPawn->Region.Zone
                || EPawn->XLevel->Model->Zones[EPawn->Region.ZoneNumber].Connectivity.Test(
                       Other->EPawn->Region.ZoneNumber))
            && (EPawn->Location - Other->EPawn->Location).SizeSquared() < 490000.0f)
            aoCloseControllers.AddItem(Other);
    }
}
