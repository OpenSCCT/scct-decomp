// online_game_over_page.cpp -- the page that follows a lost cooperative game over the network
#include "online_pause_page.h"
#include "find_widget.h"
#include "in_game_menus.h"
#include "in_game_session.h"
#include "map_list.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../magma/page_stack.h"

extern const magma::Id OnlineGameOverPage;          // P_MenuGameOver, 0x1122d54c
extern const magma::Id OnlineGameOverMenu;          // its list, 0x1122d550

// COnlineGameOverPage::COnlineGameOverPage -- all names of the class are invented
COnlineGameOverPage::COnlineGameOverPage(CInGameMenusManager *InManager)
    : CMenuPage(InManager), CChatPage(InManager), GameManager(InManager)
{
    bUsesAccountName = true;
}

// COnlineGameOverPage::~COnlineGameOverPage -- closes the page. The name is invented.
COnlineGameOverPage::~COnlineGameOverPage()
{
    Close();
    GameManager = 0;
}

// COnlineGameOverPage::Leave -- takes the page away when it is the top one. The name is invented.
void COnlineGameOverPage::Leave()
{
    if (Manager->IsTopPage(Page))
        Manager->ShowPage(Page, false, true, 0);
}

// COnlineGameOverPage::Show -- stops the game and shows the page, or takes it away. The name is invented.
void COnlineGameOverPage::Show(bool bShow)
{
    if (bShow) {
        if (!IsShown()) {
            GameManager->unk_fe0 = 1;
            CMenuPlayerView *Player = GetMenuPlayer(Manager);
            if (Player) {
                Player->eventPauseGameNotSound(1);
                Player->StopRenderWorld(1);
            }
            Manager->ShowBackVideo(true);
            magma::SelectDefaultWidget(Page);
            Manager->ShowPage(Page, true, true, 0);
            ((CMenuManagerView *)Manager)->CenterCursor();
        }
    } else if (IsShown())
        Manager->ShowPage(Page, false, true, 0);
}

// COnlineGameOverPage::OnMessageAccepted -- starts the map again for both players. The name is invented.
void COnlineGameOverPage::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_QuitLobby) {
        Message = GMapList.GetCurrent()->GetId();
        SendCoopMessage(COOP_StartMap, &Message);
    }
}

// COnlineGameOverPage::Open -- the page hears its widgets itself. The name is invented.
bool COnlineGameOverPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CChatPage::Open(InPackage)) {
        Page->ClearWidgetHandlers();
        Page->PushWidgetHandler(CWidgetListener::Handler);
        Menu->SetSelectionFlags(true, true);
        Menu->SetLineLimit(Menu->lines.size());
        bResult = true;
    }
    bOpened = bResult;
    return bOpened;
}

// COnlineGameOverPage::FindWidgets -- the page and its menu. The name is invented.
bool COnlineGameOverPage::FindWidgets()
{
    Page = FindPage(Package, OnlineGameOverPage);
    if (!Page)
        return false;
    Menu = (magma::List *)FindContent(Page, OnlineGameOverMenu);
    if (!Menu)
        return false;
    return CChatPage::FindWidgets();
}

// COnlineGameOverPage::SetTexts -- only the host can go on. The name is invented.
void COnlineGameOverPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuGameOver", L"Title", L"Localization\\PreGame_PC", true);
    if (IsMatchHost()) {
        FString Text(Localize(L"Keys", L"K_QuickLoad", L"Localization\\PreGame_PC", 0, 0, 1));
        Menu->AddLine(*Text.Caps(), 0);
        Menu->AddLine(Localize(L"MenuPause", L"Retry", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    }
    Menu->AddLine(Localize(L"MenuPause", L"QuitLobby", L"Localization\\PreGame_PC", 0, 0, 1), 0);
}

// COnlineGameOverPage::Choose -- what a line of the menu does. The name is invented.
void COnlineGameOverPage::Choose(INT Line)
{
    if (IsMatchHost()) {
        switch (Line) {
        case Load:
            Line = 1;
            SendCoopMessage(COOP_Restart, &Line);
            break;
        case Retry:
            Line = 0;
            SendCoopMessage(COOP_Restart, &Line);
            break;
        case Quit:
            Manager->ShowMessage(MESSAGE_QuitLobby,
                        Localize(L"MenuPause", L"QuitMainTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuPause", L"QuitLobbyMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1, this, L"", L"", 0, 0, 0);
            break;
        }
    } else {
        switch (Line) {
        case 0:
            Manager->ShowMessage(MESSAGE_QuitLobby,
                        Localize(L"MenuPause", L"QuitMainTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuPause", L"QuitLobbyMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1, this, L"", L"", 0, 0, 0);
            break;
        }
    }
}

// COnlineGameOverPage::OnActivate -- the chosen line, with a click. The name is invented.
bool COnlineGameOverPage::OnActivate(magma::Widget &Widget)
{
    if (Manager->GetAudio())
        Manager->GetAudio()->PlaySound(Manager->GetController()->Pawn, Manager->GetInteraction()->m_sndSelect, 3, 0, 0,
                                       0, 0);
    if (((CMenuManagerParts *)Manager)->IsRemotePlayer())
        return true;
    if (CChatPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == OnlineGameOverMenu) {
        Choose(Menu->selected);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// COnlineGameOverPage::OnPageActivated -- the first line needs a saved game. The name is invented.
bool COnlineGameOverPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        if (((CMenuManagerParts *)Manager)->IsRemotePlayer())
            return true;
        if (IsMatchHost())
            Menu->SetLineDisabled(0, !GameManager->bSaved);
    }
    return false;
}
