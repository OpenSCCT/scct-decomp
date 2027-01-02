// game_over_page.cpp -- the page that follows a lost game
#include "game_over_page.h"
#include "game_menu_view.h"
#include "load_game_menu.h"
#include "map_list.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../actor/pawns.h"
#include "../level/level.h"

// CGameOverPage::CGameOverPage -- makes the page with the saved games. All names of the class are invented.
CGameOverPage::CGameOverPage(CGameMenuView *InManager)
    : CMenuPage(InManager), GameManager(InManager), LoadPage(new(L"Menus") CLoadGamePage(InManager)), bShown(false)
{
}

// CGameOverPage::IsShown -- whether the page is up, also below another one. The name is invented.
bool CGameOverPage::IsShown()
{
    return bShown;
}

// CGameOverPage::SetTexts -- the title and the four lines of the menu. The name is invented.
void CGameOverPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuGameOver", L"Title", L"Localization\\PreGame_PC", true);
    Menu->AddLine(Localize(L"MenuSolo", L"Continue", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"Loadgame", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuPause", L"Retry", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuPause", L"Quit", L"Localization\\PreGame_PC", 0, 0, 1), 0);
}

// CGameOverPage::Hide -- takes the page away when it is the top one. The name is invented.
void CGameOverPage::Hide()
{
    if (Manager->IsTopPage(Page))
        Manager->ShowPage(Page, false, true, 0);
    bShown = false;
}

// CGameOverPage::OnEscape -- no way back from this page. The name is invented.
bool CGameOverPage::OnEscape(magma::Widget &Widget)
{
    Manager->bKeyHandled = true;
    return true;
}

// CGameOverPage::Open -- the page hears its widgets itself and opens the saved games. The name is invented.
bool CGameOverPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        Page->ClearWidgetHandlers();
        Page->PushWidgetHandler(CWidgetListener::Handler);
        bResult = LoadPage->Open(Manager->FindPackage("Save_Load_PC"));
        Menu->selectsHovered = true;
    }
    bOpened = bResult;
    return bResult;
}

// CGameOverPage::Show -- stops the game and shows the page, or takes it away. The name is invented.
void CGameOverPage::Show(bool bShow)
{
    if (bShow) {
        if (!IsShown()) {
            CMenuPlayerView *Player = GetMenuPlayer(Manager);
            if (Player) {
                Player->eventPauseGameNotSound(1);
                Player->StopRenderWorld(1);
            }
            Manager->ShowBackVideo(true);
            magma::SelectDefaultWidget(Page);
            Manager->ShowPage(Page, true, true, 0);
            ((CGameMenuView *)Manager)->CenterCursor();
            bShown = true;
        }
    } else if (IsShown()) {
        Manager->ShowPage(Page, false, true, 0);
        bShown = false;
    }
}

// CGameOverPage::HasSavedGame -- compares the map of the first saved game with the one played. The name is invented.
bool CGameOverPage::HasSavedGame()
{
    bool bResult = false;
    CPlayerProfile *Profile = Manager->Profile;
    if (Profile && Profile->SavedGames.Num() > 0) {
        CMapInfo *Map = GMapList.Find(*Manager->GetEngine()->GLevel->URL.Map);
        if (Map && Map->Id == Profile->SavedGames(0).MapId)
            bResult = true;
    }
    return bResult;
}

// CGameOverPage::OnMessageAccepted -- ends the game when the player has said so. The name is invented.
void CGameOverPage::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_QuitGame) {
        if (GameManager->GetEngine()->bMultiplayer)
            GameManager->QuitCoopGame();
        else
            GameManager->QuitGame();
    }
}

// CGameOverPage::FindWidgets -- the page and its menu. The name is invented.
bool CGameOverPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::GameOverPage);
    if (!Page)
        return false;
    Menu = (magma::List *)FindContent(Page, GameOverMenu);
    return Menu ? true : false;
}

// CGameOverPage::OnActivate -- what the chosen line of the menu does, with a click. The name is invented.
bool CGameOverPage::OnActivate(magma::Widget &Widget)
{
    if (Manager->GetAudio())
        Manager->GetAudio()->PlaySound(Manager->GetController()->Pawn, Manager->GetInteraction()->m_sndSelect, 3, 0, 0,
                                       0, 0);
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == GameOverMenu) {
        switch (Menu->selected) {
        case Continue: {
            CPlayerProfile *Profile = Manager->Profile;
            if (Profile && HasSavedGame())
                Manager->GetEngine()->m_pProfileManager->LoadGame(Manager->ProfileName, Profile, 0);
            break;
        }
        case LoadGame:
            LoadPage->Show(true);
            break;
        case Retry:
            GameManager->RestartMap(0);
            break;
        case QuitGame:
            ShowMessage(MESSAGE_QuitGame, Localize(L"MenuPause", L"QuitMainTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuPause", L"QuitMainMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1);
            break;
        }
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CGameOverPage::OnPageActivated -- the first line needs a saved game of this map. The name is invented.
bool CGameOverPage::OnPageActivated(magma::Page *InPage)
{
    Menu->SetLineDisabled(0, !HasSavedGame());
    return true;
}
