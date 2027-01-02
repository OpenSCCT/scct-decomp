// room_lan_page.cpp -- the page on which the players of a match in the local network wait for its start
#include "room_lan_page.h"
#include "manage_game_page.h"
#include "room_calls.h"
#include "session_calls.h"
#include "session_listener.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../engine/pc_game_options.h"

// VIEW: part of CPreGameMenuManager, to be joined with menu_manager.h
class CMenuManagerManageGame : public CPreGameMenuManager {
public:
    BYTE unk_member[0x164 - sizeof(CPreGameMenuManager)];
    CManageGamePage *ManageGamePage;                // 0x164
};

// CRoomLanPage::CRoomLanPage: the class and its name are invented
CRoomLanPage::CRoomLanPage(CMenuManager *InManager)
    : CMenuPage(InManager), CChatPage(InManager), PlayerList(0), ReadyIcon(0), VoiceIcon(0), NameText(0), MapText(0),
      DifficultyText(0), BriefingText(0), ReadyButton(0), ManageButton(0), PlayersTime(0), SettingsTime(0),
      bLaunched(false), bHostButtons(false), bLaunchFailed(false), bDisconnected(false)
{
}

// CRoomLanPage::~CRoomLanPage: the class and its name are invented
CRoomLanPage::~CRoomLanPage()
{
}

// CRoomLanPage::Open: the name is invented
bool CRoomLanPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CChatPage::Open(InPackage))
        return false;
    bOpened = true;
    return true;
}

// CRoomLanPage::SetTexts: the keys are those of the localization files, the name is invented
void CRoomLanPage::SetTexts()
{
    SetWidgetText(Page, RoomLanManageButton, L"CoopCommon", L"ModifyCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_SessionInfos", L"Match", L"MatchInfoCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_PlayerName_Header", L"Match", L"HeaderAgents", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Ready_Header", L"Match", L"MatchReadyCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Sound_Header", L"Match", L"VoiceCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_SessionMap", L"CoopCommon", L"MatchMapCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_SessionDifficulty", L"CoopCommon", L"MatchDifficultyCaption",
                  L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Kick", L"Match", L"KickCaption", L"Localization\\PreGame_PC", true);
}

// CRoomLanPage::Close: the name is invented
bool CRoomLanPage::Close()
{
    if (bOpened)
        CChatPage::Close();
    return true;
}

// CRoomLanPage::OnMessageAccepted: leaves the match, the name is invented
void CRoomLanPage::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_Quit) {
        if (Manager->GetEngine())
            ((UGameEngineSession *)Manager->GetEngine())->EndMultiplayerSession(1, 1);
        ClearText();
        Show(false);
    }
}

// CRoomLanPage::OnPageDeactivated: the name is invented
bool CRoomLanPage::OnPageDeactivated(magma::Page *InPage)
{
    return CChatPage::OnPageDeactivated(InPage);
}

// CRoomLanPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CRoomLanPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, RoomLanPage);
    if (!Page)
        return false;
    PlayerList = (magma::List *)FindChild(Page, RoomLanPlayers)->content;
    if (!PlayerList)
        return false;
    PlayerList->Clear();
    PlayerList->enabled = false;
    PlayerList->AddColumn(RoomLanNameColumn);
    PlayerList->AddColumn(RoomLanReadyColumn);
    PlayerList->AddColumn(RoomLanVoiceColumn);
    PlayerList->SetSelectionFlags(true, true);
    ReadyIcon = FindMaterial(Package, RoomLanReadyIcon);
    VoiceIcon = FindMaterial(Package, RoomLanVoiceIcon);
    NameText = (magma::Text *)FindContent(Page, RoomLanMatchName);
    MapText = (magma::Text *)FindContent(Page, RoomLanMap);
    DifficultyText = (magma::Text *)FindContent(Page, RoomLanDifficulty);
    BriefingText = (magma::Text *)FindContent(Page, RoomLanBriefing);
    ReadyButton = (magma::ButtonInst *)FindContent(Page, RoomLanReadyButton);
    ManageButton = (magma::Widget *)FindChild(Page, RoomLanManageButton);
    return CChatPage::FindWidgets();
}

// CRoomLanPage::OnEscape: asks before the player leaves the match, the name is invented
bool CRoomLanPage::OnEscape(magma::Widget &Widget)
{
    Manager->ShowMessage(MESSAGE_Quit,
                         Localize(L"COMMON", L"MainTitleCooperative", L"Localization\\PreGameMenus", 0, 0, 1),
                         Localize(L"LOBBY", L"QuitWarningMsg", L"Localization\\PreGameMenus", 0, 0, 1), 4, 1, this,
                         L"", L"", 0, 0, 0);
    Manager->bKeyHandled = true;
    return true;
}

// CRoomLanPage::OnActivate: the buttons of the host and of the other player, the name is invented
bool CRoomLanPage::OnActivate(magma::Widget &Widget)
{
    if (CChatPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (RoomLanReadyButton == Widget.GetId()) {
        if (IsCoopSessionRunning() && IsMatchHost()) {
            TArray<FSessionPlayer> Players;
            GetSessionPlayers(Players);
            if (Players.Num() < 2) {
                Manager->ShowMessage(
                    MESSAGE_CannotLaunch,
                    Localize(L"COMMON", L"MainTitleCooperative", L"Localization\\PreGameMenus", 0, 0, 1),
                    Localize(L"LOBBY", L"WaitOtherPlayers", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1, this, L"",
                    L"", 0, 0, 0);
                return true;
            }
            for (INT i = 0; i < Players.Num(); i++) {
                if (!Players(i).bReady && !Players(i).bHost) {
                    Manager->ShowMessage(
                        MESSAGE_CannotLaunch,
                        Localize(L"COMMON", L"MainTitleCooperative", L"Localization\\PreGameMenus", 0, 0, 1),
                        Localize(L"LOBBY", L"AllPlayersNotReady", L"Localization\\PreGame_PC", 0, 0, 1), 2, 1, 0, L"",
                        L"", 0, 0, 0);
                    return true;
                }
            }
            SetPlayerReady(true, 1);
            ((CMenuManagerSession *)Manager)->StartSession(false, 1, 0);
        } else {
            bool bReady = false;
            if (IsCoopSessionRunning() && !IsMatchHost()) {
                FSessionPlayer Player;
                GetLocalPlayer(&Player);
                bReady = !Player.bReady;
                SetPlayerReady(bReady, 1);
            }
            // The button is none that can be checked. Its method in this place of the table does nothing.
            ((magma::CheckButton *)ReadyButton)->SetChecked(bReady);
        }
        bHandled = true;
    } else if (RoomLanManageButton == Widget.GetId()) {
        if (IsMatchHost()) {
            ((CMenuManagerManageGame *)Manager)->ManageGamePage->bOnline = false;
            ((CMenuManagerManageGame *)Manager)->ManageGamePage->Show(true);
        }
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CRoomLanPage::OnPageActivated: the name is invented
bool CRoomLanPage::OnPageActivated(magma::Page *InPage)
{
    if (RoomLanPage == InPage->GetId()) {
        bDisconnected = false;
        if (CChatPage::OnPageActivated(InPage))
            return true;
        if (IsSessionRequested()) {
            if (Manager->GetEngine()->netRole == NETROLE_Host)
                ((CMenuManagerSession *)Manager)->StartSession(false, 0, 0);
            HoldChat();
            ForgetSession();
        }
        if (IsMatchHost()) {
            SetWidgetText(Page, RoomLanReadyButton, L"Match", L"MatchLaunchCaption", L"Localization\\PreGame_PC", true);
            bHostButtons = true;
            ManageButton->SetEnabled(true);
        } else {
            SetWidgetText(Page, RoomLanReadyButton, L"Match", L"MatchReadyCaption", L"Localization\\PreGame_PC", true);
            bHostButtons = false;
            ManageButton->SetEnabled(false);
        }
        UpdatePlayers(0.6f);
        UpdateSettings(0.6f);
        SetPlayerVoice(GPCGameOptions->UseVoiceChat && ((UGameEngine *)Manager->GetEngine())->VirtualSlot70(0), 1);
    }
    return false;
}

// CRoomLanPage::OnPageTick: the name is invented
bool CRoomLanPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (RoomLanPage == InPage->GetId() && !bDisconnected) {
        UpdatePlayers(Seconds);
        UpdateSettings(Seconds);
        if (IsCoopSessionRunning()) {
            if (IsMatchHost() && !bLaunchFailed && !bLaunched)
                LaunchAsHost();
            else if (!bLaunchFailed && !bLaunched)
                LaunchAsClient();
        }
    }
    return CChatPage::OnPageTick(InPage, Seconds);
}
