// in_game_reload.cpp -- which pages of a running game are saved with it and how they come back
#include "string_cleanup.h"
#include "in_game_menus.h"
#include "widget_access.h"
#include "../core/array_iterator.h"
#include "../core/fstring_inline.h"
#include "../game/hud/goggle.h"
#include "../game/interactions/computer_interaction.h"
#include "../game/mission/mission_manager.h"

extern const magma::Id SavedPausePage;              // P_Pause, 0x1122d4d8
extern const magma::Id SavedSaveGamePage;           // P_MenuSaveGame, 0x1122d4e4
extern const magma::Id SavedOnlinePausePage;        // P_PauseOnline, 0x1122d4dc

// What the page stack of the menus has in front of the stack itself. The name is invented.
struct CPageStackOwner {
    void *unk_0;
};

// The page stack of the menus. The names are invented.
// VIEW: part of the class whose page stack CMenuManager::GetPageStack returns
class CMenuPageStack : public CPageStackOwner, public magma::PageStack {
public:
    void GetPages(TArray<INT> &Ids);                // 0x2241f0
};

// VIEW: part of UEMissionManager, to be joined with mission_manager.h
class CMissionManagerView : public UEMissionManager {
public:
    FString GetNote();                              // 0x328a30, a guess
};

// CMenuPageStack::GetPages -- the names of the pages that are open
void CMenuPageStack::GetPages(TArray<INT> &Ids)
{
    for (std::vector<magma::PageStackEntry, magma::Allocator<magma::PageStackEntry> >::iterator Entry = entries.begin();
         Entry != entries.end(); ++Entry) {
        if (Entry->page)
            Ids.AddItem(Entry->page->GetId().value);
    }
}

// CInGameMenusManager::Save -- keeps the names of the open pages, without the menus over the game. The name is
// invented.
bool CInGameMenusManager::Save()
{
    AEPlayerController *Player = GetPlayer();
    if (Player) {
        Player->m_arrMenus.Empty();
        CMenuPageStack *Stack = static_cast<CMenuPageStack *>(GetPageStack());
        if (Stack)
            Stack->GetPages(Player->m_arrMenus);
        for (TArrayIterator<INT> Id(Player->m_arrMenus); Id; ++Id) {
            if (*Id == SavedPausePage.value || *Id == SavedSaveGamePage.value || *Id == SavedOnlinePausePage.value)
                Id.RemoveCurrent();
        }
    }
    return true;
}

// CInGameMenusManager::Reload -- opens the pages that a saved game had. The name is invented.
bool CInGameMenusManager::Reload()
{
    unk_fe0 = 0;
    GetInput();
    AEPlayerController *Player = GetPlayer();
    if (Player) {
        Player->bStopInput = 0;
        Player->translateMagmaKeys = 1;
        ((CMenuPlayerView *)Player)->StopRenderWorld(0);
        Player->m_bForceRumble = 0;
        ((CMenuPlayerView *)Player)->PauseGame(0);
    }
    bSaving = 0;
    if (GetLoadingScreen())
        GetLoadingScreen()->Show(false, 0);
    if (PausePage)
        PausePage->HideAll();
    if (OnlinePausePage)
        OnlinePausePage->HideAll();
    Hud.Reset();
    Hud.Clear(false);
    Opsat.Hide();
    Keypad.Hide();
    if (Training)
        Training->Hide();
    Computer.Hide();
    Sniper.Hide();
    OpticCable.Hide();
    Camera.Hide();
    Eev.Show(false);
    InteractionMenu.Show(false, false, this);
    magma::Id HudId = magma::HashName(GetEngine()->IsOnlineGame() ? "P_hudCoop" : "P_hud");
    magma::PageStack *Stack = GetPageStack();
    while (Stack->GetTopPage(false) && !(Stack->GetTopPage(false)->GetId() == HudId))
        CloseTopPage();
    bool bGoggles = false;
    if (Player && Player->Goggle)
        bGoggles = Player->Goggle->CurrentMode != 5;
    InteractionMenu.Show(bGoggles, false, this);
    if (Player) {
        for (INT i = 0; i < Player->m_arrMenus.Num(); i++) {
            magma::Id PageId(Player->m_arrMenus(i));
            if (PageId == HudId) {
                if (!Hud.IsShown())
                    Hud.Show(true);
            } else if (PageId == magma::HashName("P_QuickInventory_pc"))
                Inventory->Show(true);
            else if (PageId == magma::HashName("P_Opsat") || PageId == magma::HashName("P_Goals")
                     || PageId == magma::HashName("P_Notes") || PageId == magma::HashName("P_Datas")
                     || PageId == magma::HashName("P_Map") || PageId == magma::HashName("P_Equipment"))
                Opsat.Show(true);
            else if (PageId == magma::HashName("P_Camera"))
                Camera.Show(true);
            else if (PageId == magma::HashName("P_opticcable"))
                OpticCable.Show(true);
            else if (PageId == magma::HashName("P_Sniper"))
                Sniper.Show(true);
            else if (PageId == magma::HashName("P_EEV"))
                Eev.Show(true);
            else if (PageId == Keypad.GetPage()->GetId())
                Keypad.Show(true);
            else if (PageId == magma::HashName("P_Computer")) {
                if (Player->Interaction) {
                    FName State(L"s_Computer");
                    if (Player->IsInState(State))
                        Computer.Computer = (INT)((AEComputerInteraction *)Player->Interaction)->Computer;
                }
                Computer.Show(true);
            }
        }
    }
    if (GetPlayer() && GetPlayer()->MISSION && ((CMissionManagerView *)GetPlayer()->MISSION)->GetNote() != L"")
        Hud.ShowNote(*((CMissionManagerView *)GetPlayer()->MISSION)->GetNote());
    VirtualSlot7(17, 0, 0);
    if (GetEngine()->IsOnlineGame())
        RestoreGamma();
    return true;
}
