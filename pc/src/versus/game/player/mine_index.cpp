// mine_index.cpp -- which mine in reach the player looks at
#include "../objects/devices_layout.h"
#include "../../math/core_math.h"

enum { PT_Attacker = 1 };               // of Engine.Actor.PawnType, name invented

// SBase.SPlayerController.GetBestMineIndexToRemove
void ASPlayerController::execGetBestMineIndexToRemove(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    INT Best = IManager->SelectedInteractions;
    *(INT *)Result = Best;
    if (!Pawn || !IManager)
        return;

    FCoords View = GMath.UnitCoords * Pawn->Rotation;
    if (SPawnType == PT_Attacker)
        View = GMath.UnitCoords * MyDesiredRotation;
    FVector Eye = Pawn->Location + GMath_UnitZ * Pawn->EyeHeight + Pawn->WalkBob;
    for (INT i = 0; i < IManager->NbObjects; i++) {
        if (!IManager)
            continue;
        ASInteractObject *Object = IManager->Interactions[i];
        if (Object && Object->Owner && Object->IsA(ASMineProxInteraction::StaticClass())
            && Object->CanUse(this)) {
            if (((IManager->Interactions[i]->Owner->Location - Eye) | View.XAxis)
                > ((IManager->Interactions[Best]->Owner->Location - Eye) | View.XAxis))
                Best = i;
        }
    }
    *(INT *)Result = Best;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_MineIndex(Native *Natives)
{
    Escape(GNatives);
    Escape(&GMath);
    Natives[0] = (Native)&ASPlayerController::execGetBestMineIndexToRemove;
}
