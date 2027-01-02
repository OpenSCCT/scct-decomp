// pre_game_menus.cpp -- how the menus before a game are made, ended and told of an event
#include "pre_game_menus.h"
#include "cd_key_page.h"
#include "game_type_page.h"
#include "manage_game_page.h"
#include "in_game_session.h"
#include "magma_interaction.h"
#include "map_list.h"
#include "match_calls.h"
#include "pre_game_session.h"
#include "profile_list_page.h"
#include "session_calls.h"
#include "../actor/player_input.h"
#include "../core/app_exit.h"
#include "../core/app_text.h"
#include "../engine/client.h"
#include "../game/mission/mission_manager.h"
#include "../game/objects/player_info.h"
#include "../magma/page_stack.h"
#include "../math/app_math.h"

#include <string.h>

enum {
    MESSAGE_Exit = 59,
    MESSAGE_LoadFailed = 93
};

// CPreGameMenusManagerPC::ShowUnk150 -- shows a page that nothing has set. The name is invented.
void CPreGameMenusManagerPC::ShowUnk150(bool bShow)
{
    if (unk_150)
        ShowPage(unk_150, bShow, true, 0);
}

// CPreGameMenusManagerPC::ShowSettings -- shows the settings as they are now. The name is invented.
void CPreGameMenusManagerPC::ShowSettings(bool bShow)
{
    if (bShow)
        Options->LoadSettings();
    Options->Show(bShow);
}

// CPreGameMenusManagerPC::VirtualSlot20 -- keeps the settings and the profile. Named after its slot.
void CPreGameMenusManagerPC::VirtualSlot20()
{
    Options->SaveSettings();
    VirtualSlot16();
}

// CPreGameMenuManager::ShowProfiles -- shows the page with the profiles. The name is invented.
void CPreGameMenuManager::ShowProfiles(bool bShow)
{
    CPreGameMenusManagerPC *Menus = (CPreGameMenusManagerPC *)this;
    if (Menus->ProfilesPage)
        Menus->ProfilesPage->Show(bShow);
}

// CPreGameMenuManager::IsHostRequested -- whether the command line asks for a session. The name is invented.
bool CPreGameMenuManager::IsHostRequested()
{
    if (GUseSessionSwitches && ParseParam(appCmdLine(), L"HOST"))
        return true;
    return false;
}

// CPreGameMenuManager::IsConnectRequested -- whether the command line names a session to join, and the address of
// it without the port. The name is invented.
bool CPreGameMenuManager::IsConnectRequested(TCHAR *Address)
{
    if (GUseSessionSwitches && ParseParam(appCmdLine(), L"CONNECT")) {
        TCHAR Text[129] = L"";
        if (Parse(appCmdLine(), L"CONNECT ", Text, 129)) {
            if (Address) {
                if (strchr(appToAnsi(Text), ':')) {
                    ANSICHAR Copy[129];
                    strncpy(Copy, appToAnsi(Text), 129);
                    const ANSICHAR *Host = strtok(Copy, ":");
                    if (Host)
                        appStrncpy(Address, appFromAnsi(Host), 128);
                } else
                    appStrncpy(Address, Text, 129);
            }
            return true;
        }
    }
    return false;
}

// CPreGameMenusManagerPC::Initialize -- finds the packages and opens every page
bool CPreGameMenusManagerPC::Initialize()
{
    GetLoadingScreen() = new(L"Menus") CLoadingScreen(this);
    OpenMovies();
    APlayerController *Player = GetController();
    if (Player) {
        Player->bStopInput = 1;
        ((CMenuPlayerView *)Player)->StopRenderWorld(1);
        Player->translateMagmaKeys = 1;
    }
    MainPackage = FindPackage("main_PC");
    if (!MainPackage)
        return false;
    if (!GameTypePage)
        GameTypePage = new(L"Menus") CGameTypePage(this);
    bOpened &= GameTypePage->Open(MainPackage);
    if (!Options)
        Options = new(L"Menus") COptionsMenu(this);
    bOpened &= Options->Open();
    if (!FriendMessages)
        FriendMessages = new(L"Menus") CFriendMessagesView(this);
    bOpened &= FriendMessages->Open();
    if (!CDKeyPage)
        CDKeyPage = new(L"Menus") CCDKeyPage(this);
    bOpened &= CDKeyPage->Open(0);
    if (!ManageGamePage)
        ManageGamePage = new(L"Menus") CManageGamePage(this);
    bOpened &= ManageGamePage->Open(FindPackage("online_PC"));
    if (!ProfilesPage)
        ProfilesPage = new(L"Menus") CProfilesPage(this);
    bOpened &= ProfilesPage->Open(MainPackage);
    SetCursorPosition(magma::Point(320, 240));
    GameTypePage->Show(true);
    return bOpened;
}

// CPreGameMenusManagerPC::Shutdown -- closes and ends every page
bool CPreGameMenusManagerPC::Shutdown()
{
    APlayerController *Player = GetController();
    if (Player) {
        Player->bStopInput = 0;
        ((CMenuPlayerView *)Player)->StopRenderWorld(0);
    }
    if (GameTypePage)
        GameTypePage->Close();
    if (Options)
        Options->Close();
    if (FriendMessages)
        FriendMessages->Close();
    if (CDKeyPage)
        CDKeyPage->Close();
    if (ManageGamePage)
        ManageGamePage->Close();
    if (ProfilesPage)
        ProfilesPage->Close();
    if (GameTypePage)
        delete GameTypePage;
    if (Options)
        delete Options;
    if (FriendMessages)
        delete FriendMessages;
    if (CDKeyPage)
        delete CDKeyPage;
    if (ManageGamePage)
        delete ManageGamePage;
    if (ProfilesPage)
        delete ProfilesPage;
    GameTypePage = 0;
    Options = 0;
    FriendMessages = 0;
    CDKeyPage = 0;
    ManageGamePage = 0;
    ProfilesPage = 0;
    MainPackage = 0;
    unk_150 = 0;
    return CloseMovies();
}

// CPreGameMenusManagerPC::VirtualSlot23 -- gives the player the name of the profile. Named after its slot.
void CPreGameMenusManagerPC::VirtualSlot23()
{
    AEPlayerController *Player = (AEPlayerController *)GetController();
    Player->playerInfo->PlayerName = ProfileName;
}

// CPreGameMenusManagerPC::OnMessageAccepted -- deletes a broken saved game or ends the program. The name is invented.
void CPreGameMenusManagerPC::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_LoadFailed) {
        if (appStricmp(*LoadedName, L""))
            GetEngine()->m_pProfileManager->DeleteGame(ProfileName, GetProfile(), *LoadedName);
        magma::Page *Top = GetPageStack()->GetTopPage(true);
        if (Top && (Top->GetId() == magma::HashName("P_MenuLoadGame")
                    || Top->GetId() == magma::HashName("P_MenuSaveGame")))
            GetPageStack()->PopPage(true, 0);
    } else if (Message == MESSAGE_Exit) {
        GetMovies(this)->SetListener(0);
        GetMovies(this)->StopNow();
        if (GetEngine()->bMultiplayer) {
            FPlayerMessage Data;
            Data.Number = GetPlayerNumber();
            SendCoopMessage(COOP_Left, &Data);
        } else
            appRequestExit(0);
    }
}

// CPreGameMenusManagerPC::CPreGameMenusManagerPC -- the pages are made later
CPreGameMenusManagerPC::CPreGameMenusManagerPC(USCMagmaInteraction *InInteraction, INT InPlayer)
    : CMenuManagerParts(InInteraction, InPlayer), MainPackage(0), unk_150(0), GameTypePage(0), Options(0),
      FriendMessages(0), CDKeyPage(0), ManageGamePage(0), ProfilesPage(0), bOpened(false)
{
}

// CPreGameMenusManagerPC::~CPreGameMenusManagerPC -- the pages are gone already
CPreGameMenusManagerPC::~CPreGameMenusManagerPC()
{
}

// CPreGameMenusManagerPC::StartSession -- tells the session all about the own player. The name is invented.
void CPreGameMenusManagerPC::StartSession(bool bClient, INT bReady, INT unk_3)
{
    AEPlayerController *Player = (AEPlayerController *)GetController();
    if (Player && IsCoopSessionRunning()) {
        TCHAR Name[19] = L"";
        if (IsOnlineServiceActive())
            appStrncpy(Name, GetAccountName(), 18);
        else
            appStrncpy(Name, *ProfileName, 18);
        SetOwnModel(((UClient *)GetInteraction()->GetViewport()->GetOuter())->ShaderModel == 3, 0);
        SetOwnName(Name, 0);
        SendOwnState(0);
        ForgetOtherStations(0);
        SetOwnReady(bReady, 0);
        SetOwnHost(GetEngine()->netRole == 1, 0);
        SetOwnNetRole(GetEngine()->netRole, 0);
        SetOwnInvertMouse(Player->PlayerInput->bInvertMouseUp, 1, 0);
        SetOwnSensitivity(Player->PlayerInput->MouseSensitivity, 0);
        SetOwnScreenSize(GetInteraction()->GetViewport()->SizeX, GetInteraction()->GetViewport()->SizeY, 0);
        FMatchSettings Settings;
        GetMatchSettings(&Settings);
        FString MapName;
        CMapInfo *Map = GMapList.Find(Settings.MapId);
        if (Map)
            MapName = *Map->FileName;
        if (Player->MISSION) {
            Player->MISSION->ClearCurrentEquipments();
            Player->MISSION->GiveEquipments(MapName, IsMatchHost() ? ELOADOUTTYPE_HOST : ELOADOUTTYPE_CLIENT);
            if (Player->MISSION) {
                TArray<INT> Items;
                Items.AddItem(Player->MISSION->StartupAttach);
                Items.AddItem(Player->MISSION->AttachForegrip);
                Items.AddItem(Player->MISSION->AttachLauncher);
                Items.AddItem(Player->MISSION->AttachSniper);
                Items.AddItem(Player->MISSION->AttachShotgun);
                Items.AddItem(Player->MISSION->AmmoClipSC20k);
                Items.AddItem(Player->MISSION->AmmoClip57);
                Items.AddItem(Player->MISSION->AmmoClipShotgun);
                Items.AddItem(Player->MISSION->AmmoClipSniper);
                Items.AddItem(Player->MISSION->StickyCamera);
                Items.AddItem(Player->MISSION->StickyShocker);
                Items.AddItem(Player->MISSION->GazGrenade);
                Items.AddItem(Player->MISSION->RingAirfoilRound);
                Items.AddItem(Player->MISSION->FragGrenade);
                Items.AddItem(Player->MISSION->FlashGrenade);
                Items.AddItem(Player->MISSION->SmokeGrenade);
                Items.AddItem(Player->MISSION->WallMine);
                SetOwnEquipment(Items, 0);
            }
        }
        if (IsMatchHost())
            SetOwnUnk8E(unk_3, 0);
        SendOwnPlayer();
    }
}

// CPreGameMenusManagerPC::OnEvent -- a saved game is broken, or the program is to end
bool CPreGameMenusManagerPC::OnEvent(INT Event, INT Option, const TCHAR *Name)
{
    switch (Event) {
    case 11:
        if (IsOnlineServiceActive()) {
            ANSICHAR MatchName[33] = "";
            ANSICHAR *NameStart = MatchName;
            FMatchSettings Settings;
            INT Match;
            INT unk_2;
            INT unk_3;
            if (GetJoinedMatch(&Match, &unk_2, &unk_3, &NameStart, &Settings))
                LeaveOnlineMatch(Match, false);
            LeaveLobby();
            LeaveOnlineService();
        }
        StopSession(0);
        appRequestExit(0);
        break;
    case 20:
        if (Option) {
            if (Name)
                LoadedName = Name;
            else
                LoadedName = L"";
            if (GetMessages().GetShownMessage() != MESSAGE_LoadFailed)
                ShowMessage(MESSAGE_LoadFailed,
                            Localize(L"LOADSAVE", L"LoadGameErrorTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                            Localize(L"LOADSAVE", L"LoadGameErrorMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1,
                            this, L"", L"", 0, 0, 0);
        }
        return true;
    case 40:
        if (Option == 1)
            OnMessageAccepted(MESSAGE_Exit);
        else
            ShowMessage(MESSAGE_Exit, Localize(L"Misc", L"ConfirmExitTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"Misc", L"ConfirmExitMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 5, this, L"",
                        L"", 0, 0, 0);
        break;
    }
    return false;
}

// CPreGameMenusManagerPC::IsPartnerMenu -- whether these are the menus of the player at the other end of the network
UBOOL CMenuManagerParts::IsPartner()
{
    return GetController()->bRemote;
}
