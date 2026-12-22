// versus_mines_launcher_remove_oldest.cpp -- takes back the oldest mine a player has placed
#include "versus_sbase_launchers_layout.h"

struct ASGadMultiMinesLauncher_eventUpdateRemoveMineUsabilityOnClient_Parms {
    UBOOL val;
};

// ASGadMultiMinesLauncher::eventUpdateRemoveMineUsabilityOnClient
inline void ASGadMultiMinesLauncher::eventUpdateRemoveMineUsabilityOnClient(UBOOL val)
{
    ASGadMultiMinesLauncher_eventUpdateRemoveMineUsabilityOnClient_Parms Parms;
    Parms.val = val;
    ProcessEvent(FindFunctionChecked(NAME_UpdateRemoveMineUsabilityOnClient, 0), &Parms, 0);
}

// SBase.SGadMultiMinesLauncher.AskServerToRemoveOldestMine: destroys the oldest mine of a type a
// player placed, or only looks for it, and tells the client whether there was one.
void ASGadMultiMinesLauncher::execAskServerToRemoveOldestMine(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, PC);
    P_GET_BYTE(MineType);
    P_GET_UBOOL_OPTX(bTest, 0);
    P_FINISH;

    if (PC) {
        ASMines *Oldest = 0;
        for (INT i = 0; i < GetLevel()->GamePlayObjects.Num(); i++) {
            ASMines *Mine = (ASMines *)GetLevel()->GamePlayObjects(i);
            if (Mine && Mine->IsA(ASMines::StaticClass()) && PC == Mine->PcOwner
                && MineType == Mine->iMineType) {
                if (!Oldest)
                    Oldest = Mine;
                if (Mine->fSpawnedTime < Oldest->fSpawnedTime)
                    Oldest = Mine;
            }
        }
        if (!bTest && Oldest)
            GetLevel()->DestroyActor(Oldest, 0);
        eventUpdateRemoveMineUsabilityOnClient(Oldest ? true : false);
    }
}
