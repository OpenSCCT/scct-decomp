// in_game_menus.cpp -- how the menus of a running game are made and ended
#include "in_game_menus.h"
#include "map_list.h"
#include "../engine/map_names.h"
#include "../engine/engine.h"
#include "../level/level.h"
#include "session_calls.h"

// CInGameMenusManager constructor -- makes the pages that every game has
CInGameMenusManager::CInGameMenusManager(USCMagmaInteraction *InInteraction, INT InPlayer)
    : CMenuManagerParts(InInteraction, InPlayer), State(0), unk_a20(0), unk_a24(0), unk_a28(0), Hud(this),
      Inventory(new(L"Menus") CQuickInventoryPage(this)), PausePage(0), OnlinePausePage(0),
      Options(new(L"Menus") COptionsMenu(this)), Opsat(this), InteractionMenu(this), Camera(this), OpticCable(this),
      Sniper(this), Eev(this), Ruler(this), Keypad(this), Computer(this), ChatEntry(this), Chat(this), bSaving(0),
      bSaved(false), Training(0)
{
}

// CInGameMenusManager destructor -- ends the pages that are allocated on their own
CInGameMenusManager::~CInGameMenusManager()
{
    Shutdown();
    if (PausePage)
        delete PausePage;
    if (OnlinePausePage)
        delete OnlinePausePage;
    if (Options)
        delete Options;
    if (Inventory)
        delete Inventory;
    PausePage = 0;
    OnlinePausePage = 0;
    Options = 0;
    Inventory = 0;
}

// CInGameMenusManager::Initialize -- finds the packages and opens every page
bool CInGameMenusManager::Initialize()
{
    GetLoadingScreen() = new(L"Menus") CLoadingScreen(this);
    OpenMovies();
    unk_fe0 = 0;
    GetInput();
    if (GetEngine()->bMultiplayer) {
        if (GetEngine()->IsSplitScreen())
            unk_18 = 5;
        else
            unk_18 = IsSessionInvited() ? 3 : 4;
    } else
        unk_18 = 1;
    if (GetEngine()->IsOnlineGame() && !GetController()->bRemote) {
        CSessionListener *Listener = this;
        SetSessionListener(Listener);
        Listener->OnPlayersChanged();
    }
    APlayerController *Player = GetController();
    if (Player) {
        Player->bStopInput = 0;
        Player->translateMagmaKeys = 1;
    }
    VirtualSlot7(17, 0, 0);
    GiveEquipment();
    magma::Package *HudPackage = FindPackage(GetEngine()->IsSplitScreen() ? "hud_split" : "hud_PC");
    if (!HudPackage)
        return false;
    if (GetEngine()->IsOnlineGame()) {
        bCoopPages = 1;
        OnlinePausePage = new(L"Menus") COnlinePausePage(this);
        if (PausePage)
            delete PausePage;
        PausePage = 0;
    } else {
        bCoopPages = 0;
        PausePage = new(L"Menus") CPausePage((CGameMenuView *)this);
        if (OnlinePausePage)
            delete OnlinePausePage;
        OnlinePausePage = 0;
    }
    bInitialized = Hud.Open();
    Inventory->Open(HudPackage);
    Options->Open();
    if (OnlinePausePage)
        OnlinePausePage->Open(FindPackage("pause_PC"));
    if (PausePage)
        PausePage->Open(FindPackage("pause_PC"));
    Opsat.Open();
    InteractionMenu.Open(HudPackage);
    Camera.Open(HudPackage);
    OpticCable.Open(HudPackage);
    Sniper.Open(HudPackage);
    Eev.Open(HudPackage);
    Ruler.Open(HudPackage);
    Keypad.Open(HudPackage);
    ChatEntry.Open(HudPackage);
    Chat.Open(HudPackage);
    Computer.Open();
    CMapInfo *Map;
    {
        FString Name(RemoveMapExtension(GetController()->GetLevel()->URL.Map));
        Map = GMapList.Find(*Name);
    }
    if (Map && (Map->unk_7c & 2) && !Training) {
        Training = new(L"CTrainingUI") CTrainingUI(this);
        Training->Open();
    }
    if (bInitialized)
        Hud.Show(true);
    State = 1;
    return bInitialized;
}

// CInGameMenusManager::Shutdown -- closes every page
bool CInGameMenusManager::Shutdown()
{
    if (!bInitialized)
        return false;
    if (GetEngine()->IsOnlineGame() && !GetController()->bRemote)
        RemoveSessionListener(this);
    Hud.Close();
    Inventory->Close();
    Options->Close();
    if (OnlinePausePage)
        OnlinePausePage->Close();
    if (PausePage)
        PausePage->Close();
    Opsat.Close();
    InteractionMenu.Close();
    Camera.Close();
    OpticCable.Close();
    Sniper.Close();
    Eev.Close();
    Keypad.Close();
    ChatEntry.Close();
    Chat.Close();
    Computer.Close();
    if (Training)
        Training->Close();
    if (Training)
        delete Training;
    Training = 0;
    bSaving = 0;
    bInitialized = false;
    State = 0;
    return CloseMovies();
}
