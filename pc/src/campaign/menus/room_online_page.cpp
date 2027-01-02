// room_online_page.cpp -- the page on which the players of an online match wait for its start
#include "room_online_page.h"
#include "room_calls.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"

// CRoomOnlinePage::CRoomOnlinePage: the class and its name are invented
CRoomOnlinePage::CRoomOnlinePage(CMenuManager *InManager)
    : CMenuPage(InManager), CChatPage(InManager), CConnectedPage(InManager), PlayerList(0), ReadyIcon(0),
      VoiceIcon(0), NameText(0), MapText(0), DifficultyText(0), BriefingText(0), ReadyButton(0), KickButton(0),
      ManageButton(0), Match(0), Lobby(0), PlayerCount(0), CheckTime(0), PlayersTime(0), SettingsTime(0),
      bCounting(false), bHostButtons(false), bLaunchFailed(false), bWasHost(false)
{
    bUsesAccountName = true;
}

// CRoomOnlinePage::~CRoomOnlinePage: the class and its name are invented
CRoomOnlinePage::~CRoomOnlinePage()
{
    Close();
}

// CRoomOnlinePage::Open: the name is invented
bool CRoomOnlinePage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CChatPage::Open(InPackage))
        return false;
    bOpened = true;
    return true;
}

// CRoomOnlinePage::SetTexts: the keys are those of the localization files, the name is invented
void CRoomOnlinePage::SetTexts()
{
    SetWidgetText(Page, RoomOnlineManageButton, L"CoopCommon", L"ModifyCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_SessionInfos", L"Match", L"MatchInfoCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_PlayerName_Header", L"Match", L"HeaderAgents", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Ready_Header", L"Match", L"MatchReadyCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Sound_Header", L"Match", L"VoiceCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_SessionMap", L"CoopCommon", L"MatchMapCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_SessionDifficulty", L"CoopCommon", L"MatchDifficultyCaption",
                  L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Kick", L"Match", L"KickCaption", L"Localization\\PreGame_PC", true);
}

// CRoomOnlinePage::Close: the name is invented
bool CRoomOnlinePage::Close()
{
    if (bOpened)
        CChatPage::Close();
    return true;
}

// CRoomOnlinePage::Show: the name is invented
void CRoomOnlinePage::Show(bool bShow)
{
    CMenuPage::Show(bShow);
    if (bShow)
        magma::SelectDefaultWidget(Page);
}

// CRoomOnlinePage::MatchFound: keeps the number of the players of this match, the name is invented
void CRoomOnlinePage::MatchFound(void *Context, INT InMatch, INT InLobby, const ANSICHAR *Name, INT InPlayerCount,
                                 const FFoundSettings *Found, const ANSICHAR *Version)
{
    CRoomOnlinePage *Page = (CRoomOnlinePage *)Context;
    if (InMatch == Page->Match && InLobby == Page->Lobby)
        Page->PlayerCount = InPlayerCount;
}

// CRoomOnlinePage::OnPageDeactivated: the name is invented
bool CRoomOnlinePage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        SetPlayerAddedFunction(0, (MatchPlayerFunction)0);
        SetPlayerRemovedFunction(0, (MatchPlayerFunction)0);
        SetMatchFoundFunction(0, 0);
    }
    CChatPage::OnPageDeactivated(InPage);
    return false;
}

// CRoomOnlinePage::OnEscape: asks before the player leaves the match, the name is invented
bool CRoomOnlinePage::OnEscape(magma::Widget &Widget)
{
    if (GOnlineServiceLost) {
        if (Manager->GetEngine() && IsInSession())
            ((UGameEngineSession *)Manager->GetEngine())->EndMultiplayerSession(0, 1);
        if (Match)
            LeaveOnlineMatch(Match, false);
        Match = 0;
        return CConnectedPage::OnEscape(Widget);
    }
    Manager->ShowMessage(MESSAGE_Quit,
                         Localize(L"COMMON", L"MainTitleCooperative", L"Localization\\PreGameMenus", 0, 0, 1),
                         Localize(L"LOBBY", L"QuitWarningMsg", L"Localization\\PreGameMenus", 0, 0, 1), 4, 1, this,
                         L"", L"", 0, 0, 0);
    Manager->bKeyHandled = true;
    return true;
}

// CRoomOnlinePage::OnSessionEnded: the host sent the player away, the name is invented
void CRoomOnlinePage::OnSessionEnded()
{
    if (Match)
        LeaveOnlineMatch(Match, true);
    Match = 0;
    ClearText();
    Manager->ShowMessage(MESSAGE_Kicked,
                         Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                         Localize(L"COMMON", L"SessionKickMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2, 0, this,
                         L"", L"", 0, 0, 0);
    Show(false);
}

// CRoomOnlinePage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CRoomOnlinePage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, RoomOnlinePage);
    if (!Page)
        return false;
    PlayerList = (magma::List *)FindChild(Page, RoomOnlinePlayers)->content;
    if (!PlayerList)
        return false;
    PlayerList->Clear();
    PlayerList->enabled = false;
    PlayerList->AddColumn(RoomOnlineNameColumn);
    PlayerList->AddColumn(RoomOnlineReadyColumn);
    PlayerList->AddColumn(RoomOnlineVoiceColumn);
    PlayerList->SetSelectionFlags(true, true);
    ReadyIcon = FindMaterial(Package, RoomOnlineReadyIcon);
    VoiceIcon = FindMaterial(Package, RoomOnlineVoiceIcon);
    NameText = (magma::Text *)FindContent(Page, RoomOnlineMatchName);
    NameText->SetText(L"");
    MapText = (magma::Text *)FindContent(Page, RoomOnlineMap);
    DifficultyText = (magma::Text *)FindContent(Page, RoomOnlineDifficulty);
    BriefingText = (magma::Text *)FindContent(Page, RoomOnlineBriefing);
    ReadyButton = (magma::ButtonInst *)FindContent(Page, RoomOnlineReadyButton);
    KickButton = FindChild(Page, RoomOnlineKickButton);
    ManageButton = FindChild(Page, RoomOnlineManageButton);
    return CChatPage::FindWidgets();
}
