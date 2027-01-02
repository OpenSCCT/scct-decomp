// online_pause_page.cpp -- the page that stops a cooperative game over the network
#include "string_cleanup.h"
#include "online_pause_page.h"
#include "find_widget.h"
#include "in_game_menus.h"
#include "in_game_session.h"
#include "map_list.h"
#include "widget_access.h"
#include "../core/app_memory.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../engine/load_map_views.h"
#include "../game/objects/player_info.h"
#include "../magma/instances.h"
#include "../magma/page_stack.h"

extern const magma::Id OnlinePausePage;             // P_PauseOnline, 0x1122d57c
extern const magma::Id OnlinePauseMenu;             // Lst_menu, 0x1122d580
extern const magma::Id OnlinePauseReady;            // B_LocalReady, 0x1122d584
extern const magma::Id OnlinePausePartner;          // B_RemoteReady, 0x1122d588
extern const magma::Id OnlinePauseResume;           // B_ResumeGame, 0x1122d58c

// What the host tells the partner when he saves the game.
struct FSaveMessage {
    INT bAsk;
    TCHAR Name[10];
};

// One of the two players, by his place in the list.
inline AEPlayerController *GetPlayerAt(UViewport *Viewport, BYTE Index)
{
    return (AEPlayerController *)static_cast<FMapPlayers *>(Viewport->InputSelector)->GetControllerAt(Index);
}

// COnlinePausePage::COnlinePausePage -- all names of the class are invented
COnlinePausePage::COnlinePausePage(CInGameMenusManager *InManager)
    : CMenuPage(InManager), CChatPage(InManager), GameManager(InManager), MenuWidget(0), Menu(0), ReadyButton(0),
      PartnerButton(0), ResumeButton(0), bShown(false)
{
}

// COnlinePausePage::~COnlinePausePage -- closes the page. The name is invented.
COnlinePausePage::~COnlinePausePage()
{
    Close();
    GameManager = 0;
}

// COnlinePausePage::Close -- forgets the widgets. The name is invented.
bool COnlinePausePage::Close()
{
    if (bOpened) {
        CChatPage::Close();
        MenuWidget = 0;
        ReadyButton = 0;
        PartnerButton = 0;
        ResumeButton = 0;
        Menu = 0;
        bOpened = false;
    }
    return true;
}

// COnlinePausePage::Leave -- closes every page above this one and lets the game go on. The name is invented.
void COnlinePausePage::Leave()
{
    if (IsShown()) {
        ((CMenuManagerView *)Manager)->CenterCursor();
        while (!Manager->IsTopPage(Page))
            ((CMenuManagerView *)Manager)->CloseTopPage();
        Manager->ShowPage(Page, false, true, 0);
        CMenuPlayerView *Player = GetMenuPlayer(Manager);
        if (Player) {
            Player->ReleaseInput();
            Player->StopRenderWorld(0);
            Player->PauseGame(0);
        }
        bShown = false;
    }
}

// COnlinePausePage::HideAll -- hides the page and the settings. The name is invented.
void COnlinePausePage::HideAll()
{
    Manager->ShowSettings(false);
    if (IsShown()) {
        if (Manager->IsTopPage(Page))
            Manager->ShowPage(Page, false, true, 0);
        bShown = false;
    }
}

// COnlinePausePage::OnPageDeactivated -- whether the page is this one. The name is invented.
bool COnlinePausePage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        CChatPage::OnPageDeactivated(InPage);
        return true;
    }
    return false;
}

// COnlinePausePage::Open -- opens the page with all lines of the menu. The name is invented.
bool COnlinePausePage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CChatPage::Open(InPackage)) {
        Menu->SetSelectionFlags(true, true);
        Menu->SetLineLimit(Menu->lines.size());
        bResult = true;
    }
    bOpened = bResult;
    return bOpened;
}

// COnlinePausePage::FindWidgets -- the page, its menu and its buttons. The name is invented.
bool COnlinePausePage::FindWidgets()
{
    Page = FindPage(Package, OnlinePausePage);
    if (!Page)
        return false;
    MenuWidget = (magma::Widget *)FindWidget(Page, OnlinePauseMenu);
    if (!MenuWidget)
        return false;
    Menu = (magma::List *)MenuWidget->content;
    ReadyButton = (magma::CheckButton *)FindWidget(Page, OnlinePauseReady);
    if (!ReadyButton)
        return false;
    PartnerButton = (magma::CheckButton *)FindWidget(Page, OnlinePausePartner);
    if (!PartnerButton)
        return false;
    ResumeButton = (magma::Widget *)FindWidget(Page, OnlinePauseResume);
    if (!ResumeButton)
        return false;
    return CChatPage::FindWidgets();
}

// COnlinePausePage::Show -- stops the game and shows the page, or the other way round. The name is invented.
void COnlinePausePage::Show(bool bShow)
{
    if (bShow) {
        if (!IsShown()) {
            {
                FString Empty(L"");
                ((CMenuManagerParts *)Manager)->ShowWait(false, Empty, 0);
            }
            CMenuPlayerView *Player = GetMenuPlayer(Manager);
            if (Player) {
                Player->StopInput();
                Player->PauseGame(1);
                Player->StopRenderWorld(1);
            }
            ((CMenuManagerView *)Manager)->CenterCursor();
            magma::SelectDefaultWidget(Page);
            ClearText();
            Manager->ShowPage(Page, true, true, 0);
            bShown = true;
        }
    } else if (IsShown() && Manager->IsTopPage(Page)) {
        ((CMenuManagerView *)Manager)->CenterCursor();
        CMenuPlayerView *Player = GetMenuPlayer(Manager);
        if (Player) {
            Player->ReleaseInput();
            Player->StopRenderWorld(0);
            Player->PauseGame(0);
        }
        bShown = false;
    }
}

// COnlinePausePage::AskForSave -- asks the partner to save too, when both can. The name is invented.
void COnlinePausePage::AskForSave()
{
    UViewport *Viewport = GameManager->GetInteraction()->GetViewport();
    AEPlayerController *Partner = GetPlayerAt(Viewport, 1);
    AEPlayerController *Player = GetPlayerController();
    if (Player->eventCanSaveGame() && Partner->eventCanSaveGame()) {
        FSaveMessage Message;
        appMemzero(&Message, sizeof(Message));
        Message.bAsk = 1;
        SendCoopMessage(COOP_Save, &Message);
    } else
        Manager->ShowMessage(MESSAGE_SaveError,
                    Localize(L"LOADSAVE", L"SaveGameErrorSaveTitle", L"Localization\\PreGameMenus", 0, 0, 1),
                    Localize(L"LOADSAVE", L"SaveGameErrorSaveMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1, this, L"", L"", 0, 0, 0);
}

// COnlinePausePage::OnMessageAccepted -- what the host has confirmed happens for both. The name is invented.
void COnlinePausePage::OnMessageAccepted(INT Message)
{
    if (Manager->GetEngine()->IsOnlineGame() && GameManager->IsRemotePlayer())
        return;
    if (Message == MESSAGE_QuitLobby) {
        Message = GMapList.GetCurrent()->GetId();
        SendCoopMessage(COOP_StartMap, &Message);
    } else if (Message == MESSAGE_Retry) {
        if (IsPlayerReady(1)) {
            Message = 0;
            SendCoopMessage(COOP_Restart, &Message);
        } else
            Manager->ShowMessage(MESSAGE_Retry,
                                 Localize(L"MenuPause", L"WaitRemoteTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                                 Localize(L"MenuPause", L"WaitRemoteMsg", L"Localization\\PreGame_PC", 0, 0, 1), 2, 1, 0, L"",
                                 L"", 0, 0, 0);
    } else if (Message == MESSAGE_Load) {
        if (IsPlayerReady(1)) {
            Message = 1;
            SendCoopMessage(COOP_Restart, &Message);
        } else
            Manager->ShowMessage(MESSAGE_Retry,
                                 Localize(L"MenuPause", L"WaitRemoteTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                                 Localize(L"MenuPause", L"WaitRemoteMsg", L"Localization\\PreGame_PC", 0, 0, 1), 2, 1, 0, L"",
                                 L"", 0, 0, 0);
    }
}

// COnlinePausePage::SetReady -- shows whether one of the players is ready to go on. The name is invented.
void COnlinePausePage::SetReady(bool bPartner, bool bReady, bool bAlways)
{
    UViewport *Viewport = GameManager->GetInteraction()->GetViewport();
    FString Name;
    magma::CheckButton *Button;
    if (bPartner) {
        Button = PartnerButton;
        Name = GetPlayerAt(Viewport, 1)->playerInfo->PlayerName;
    } else {
        Button = ReadyButton;
        Name = GetPlayerAt(Viewport, 0)->playerInfo->PlayerName;
    }
    if (Button->checked != bReady || bAlways) {
        Button->SetChecked(bReady);
        const TCHAR *Key = bReady ? L"PlayerReady" : L"PlayerNotReady";
        FString Text = FString::Printf(Localize(L"MenuPause", Key, L"Localization\\PreGame_PC", 0, 0, 1), Name);
        ((magma::AreaInst *)Button->content)->SetDefaultText(*Text);
        if (IsMatchHost() && bPartner) {
            bool bDisabled = !bReady;
            Menu->SetLineDisabled(0, bDisabled);
            Menu->SetLineDisabled(1, bDisabled);
        }
    }
}

// COnlinePausePage::Choose -- what a line of the menu does. The name is invented.
void COnlinePausePage::Choose(INT Line)
{
    if (IsMatchHost()) {
        switch (Line) {
        case Retry:
            Manager->ShowMessage(MESSAGE_Retry, Localize(L"MenuPause", L"RetryTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuPause", L"RetryMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1, this, L"", L"", 0, 0, 0);
            break;
        case QuickSave:
            AskForSave();
            break;
        case QuickLoad:
            Manager->ShowMessage(MESSAGE_Load, Localize(L"MenuLoadGame", L"Load", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuLoadGame", L"LoadSaveMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1, this, L"", L"", 0, 0, 0);
            break;
        case Settings:
            SetReady(false, false, false);
            SetPlayerReady(0);
            Manager->ShowSettings(true);
            break;
        case Quit:
            Manager->ShowMessage(MESSAGE_QuitLobby,
                        Localize(L"MenuPause", L"QuitMainTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuPause", L"QuitLobbyMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1, this, L"", L"", 0, 0, 0);
            break;
        }
    } else {
        SetReady(false, false, false);
        SetPlayerReady(0);
        switch (Line) {
        case 0:
            Manager->ShowSettings(true);
            break;
        case 1:
            Manager->ShowMessage(MESSAGE_QuitLobby,
                        Localize(L"MenuPause", L"QuitMainTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuPause", L"QuitLobbyMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1, this, L"", L"", 0, 0, 0);
            break;
        }
    }
}

// COnlinePausePage::OnPageActivated -- shows who is ready. The name is invented.
bool COnlinePausePage::OnPageActivated(magma::Page *InPage)
{
    if (Manager->GetEngine()->IsOnlineGame() && GameManager->IsRemotePlayer())
        return true;
    if (InPage->id == Page->GetId()) {
        CChatPage::OnPageActivated(InPage);
        if (IsMatchHost())
            ResumeButton->SetEnabled(true);
        else
            ResumeButton->SetEnabled(false);
        PartnerButton->SetEnabled(false);
        if (Manager->GetEngine()->IsOnlineGame()) {
            bool bReady = false;
            if (IsPlayerReady(1))
                bReady = true;
            SetReady(true, bReady, true);
            bReady = false;
            if (IsPlayerReady(0))
                bReady = true;
            SetReady(false, bReady, true);
        }
        return true;
    }
    return false;
}

// COnlinePausePage::OnPageTick -- lets the host go on when both are ready. The name is invented.
bool COnlinePausePage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (Manager->GetEngine()->IsOnlineGame() && !GameManager->IsRemotePlayer()) {
        if (!(InPage->id == Page->GetId()))
            return false;
        CChatPage::OnPageTick(InPage, Seconds);
        bool bPartnerReady = false;
        bool bReady = false;
        if (IsPlayerReady(1))
            bPartnerReady = true;
        SetReady(true, bPartnerReady, false);
        if (IsPlayerReady(0))
            bReady = true;
        if (IsMatchHost()) {
            ResumeButton->SetEnabled(bPartnerReady && bReady);
            bool bDisabled = !(bPartnerReady && GameManager->bSaved);
            if (bDisabled != Menu->IsLineDisabled(QuickLoad))
                Menu->SetLineDisabled(QuickLoad, bDisabled);
        }
    }
    return true;
}

// COnlinePausePage::OnActivate -- the menu and the three buttons. The name is invented.
bool COnlinePausePage::OnActivate(magma::Widget &Widget)
{
    if (Manager->GetEngine()->IsOnlineGame() && GameManager->IsRemotePlayer())
        return true;
    if (CChatPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == OnlinePauseMenu) {
        Choose(Menu->selected);
        bHandled = true;
    } else if (Widget.GetId() == OnlinePauseReady) {
        SetReady(false, ReadyButton->checked, true);
        SetPlayerReady(ReadyButton->checked);
        bHandled = true;
    } else if (Widget.GetId() == OnlinePausePartner)
        bHandled = true;
    else if (Widget.GetId() == OnlinePauseResume) {
        if (IsMatchHost())
            PauseCoopGame(0);
        else
            bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}
