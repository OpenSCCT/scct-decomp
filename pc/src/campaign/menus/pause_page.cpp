// pause_page.cpp -- the page that stops a running game
#include "pause_page.h"
#include "game_menu_view.h"
#include "load_game_menu.h"
#include "save_game_page.h"
#include "training_page.h"
#include "widget_access.h"
#include "../core/app_text.h"

// CPausePage::SetTexts -- the title and the six lines of the menu. All names of the class are invented.
void CPausePage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuPause", L"Title", L"Localization\\PreGame_PC", true);
    Menu->AddLine(Localize(L"MenuPause", L"Savegame", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"Loadgame", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuPause", L"Retry", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"Settings", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"TRAINING", L"TrainingVideos", L"Localization\\PreGameMenus", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuPause", L"Quit", L"Localization\\PreGame_PC", 0, 0, 1), 0);
}

// CPausePage::Close -- closes the page and the three pages that it owns. The name is invented.
bool CPausePage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        SavePage->Close();
        LoadPage->Close();
        VideosPage->Close();
        Menu = 0;
        bOpened = false;
    }
    return true;
}

// CPausePage::OnMessageAccepted -- leaves the game or starts the map again. The name is invented.
void CPausePage::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_QuitGame)
        GameManager->QuitGame();
    else if (Message == MESSAGE_Retry)
        GameManager->RestartMap(0);
}

// CPausePage::CPausePage -- makes the pages for saving, loading and the training videos. The name is invented.
CPausePage::CPausePage(CGameMenuView *InManager)
    : CMenuPage(InManager), GameManager(InManager), SavePage(new(L"Menus") CSaveGamePage(InManager)),
      LoadPage(new(L"Menus") CLoadGamePage(InManager)), VideosPage(new(L"Menus") CTrainingPage(InManager)), Menu(0),
      bShown(false)
{
}

// CPausePage::IsShown -- whether the game is stopped, also below another page. The name is invented.
bool CPausePage::IsShown()
{
    return bShown;
}

// CPausePage::~CPausePage -- closes and deletes its pages. The name is invented.
CPausePage::~CPausePage()
{
    Close();
    delete SavePage;
    delete LoadPage;
    delete VideosPage;
    SavePage = 0;
    LoadPage = 0;
    VideosPage = 0;
    GameManager = 0;
}

// CPausePage::Open -- opens the page and its pages in the package of the save games. The name is invented.
bool CPausePage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        bResult = SavePage->Open(Manager->FindPackage("Save_Load_PC"));
        bResult &= LoadPage->Open(Manager->FindPackage("Save_Load_PC"));
        bResult &= VideosPage->Open(Manager->FindPackage("Save_Load_PC"));
        Manager->GetEngine()->bCanStopVideo = 0;
        Menu->selectsHovered = true;
        Page->PushHandler(Manager->Movies);
    }
    bOpened = bResult;
    return bResult;
}

// CPausePage::Leave -- closes every page above this one and lets the game go on. The name is invented.
void CPausePage::Leave()
{
    if (IsShown()) {
        while (!Manager->IsTopPage(Page)) {
            if (Manager->IsTopPage("P_MsgBox"))
                return;
            ((CGameMenuView *)Manager)->CloseTopPage();
        }
        Manager->ShowPage(Page, false, true, 0);
        CMenuPlayerView *Player = GetMenuPlayer(Manager);
        if (Player) {
            Player->ReleaseInput();
            Player->StopRenderWorld(0);
        }
        GetMovies(Manager)->StopNow();
        Manager->ShowBackVideo(true);
        bShown = false;
    }
}

// CPausePage::HideAll -- hides the page and everything that it has opened. The name is invented.
void CPausePage::HideAll()
{
    if (SavePage->IsShown())
        SavePage->Show(false);
    if (LoadPage->IsShown())
        LoadPage->Show(false);
    if (VideosPage->IsShown())
        VideosPage->Show(false);
    Manager->ShowSettings(false);
    if (IsShown()) {
        GetMovies(Manager)->StopNow();
        magma::Area *Video = FindArea(Manager->FindPackage("system_PC"), "A_Back_video");
        if (Video)
            Video->SetVisible(true, true);
        if (Manager->IsTopPage(Page))
            Manager->ShowPage(Page, false, true, 0);
        bShown = false;
    }
}

// CPausePage::OnEscape -- the button that leads back leaves the page. The name is invented.
bool CPausePage::OnEscape(magma::Widget &Widget)
{
    bool bHandled = false;
    if (Widget.GetId() == magma::HashName("B_Back")) {
        Show(false);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CPausePage::OnPageDeactivated -- whether the page is this one. The name is invented.
bool CPausePage::OnPageDeactivated(magma::Page *InPage)
{
    return InPage->id == Page->GetId();
}

// CPausePage::FindWidgets -- the page and its menu. The name is invented.
bool CPausePage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::PausePage);
    if (!Page)
        return false;
    Menu = (magma::List *)FindContent(Page, PauseMenu);
    return Menu ? true : false;
}

// CPausePage::OnActivate -- what the chosen line of the menu does. The name is invented.
bool CPausePage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == PauseMenu) {
        switch (Menu->selected) {
        case SaveGame:
            SavePage->Show(true);
            break;
        case LoadGame:
            LoadPage->Show(true);
            break;
        case Retry:
            ShowMessage(MESSAGE_Retry, Localize(L"MenuPause", L"RetryTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuPause", L"RetryMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1);
            break;
        case Settings:
            Manager->ShowSettings(true);
            break;
        case TrainingVideos:
            VideosPage->Show(true);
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

// CPausePage::Show -- stops the game and shows the page, or the other way round. The name is invented.
void CPausePage::Show(bool bShow)
{
    if (bShow) {
        if (!IsShown()) {
            CMenuPlayerView *Player = GetMenuPlayer(Manager);
            if (Player) {
                Player->StopInput();
                Player->PauseGame(1);
                Player->StopRenderWorld(1);
            }
            Manager->ShowBackVideo(false);
            CMenuManager *Menus = Manager;
            {
                FString Name(L"back_menu_PC.bik");
                Menus->Movies->Play(Name, false, true, true, false);
            }
            ((CGameMenuView *)Manager)->CenterCursor();
            magma::SelectDefaultWidget(Page);
            Manager->ShowPage(Page, true, true, 0);
            bShown = true;
        }
    } else if (IsShown() && Manager->IsTopPage(Page)) {
        GetMovies(Manager)->StopNow();
        Manager->ShowPage(Page, false, true, 0);
        CMenuPlayerView *Player = GetMenuPlayer(Manager);
        if (Player) {
            Player->ReleaseInput();
            Player->StopRenderWorld(0);
            Player->PauseGame(0);
        }
        Manager->ShowBackVideo(true);
        bShown = false;
    }
}

// CPausePage::OnPageActivated -- the first line works only where the game can be saved. The name is invented.
bool CPausePage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        if (Manager->GetController()->eventCanSaveGame())
            Menu->EnableLine(0);
        else
            Menu->DisableLine(0);
        return true;
    }
    return false;
}
