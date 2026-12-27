// solo_page.cpp -- the menu of the single player game
#include "solo_page.h"
#include "difficulty_menu.h"
#include "extras_menu.h"
#include "load_game_menu.h"
#include "training_page.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// CSoloPage::CSoloPage
CSoloPage::CSoloPage(CMenuManager *InManager) : CMenuPage(InManager), ProfileText(0), Menu(0)
{
    LoadGamePage = new(L"Menus") CLoadGamePage(InManager);
    DifficultyPage = new(L"Menus") CDifficultyPage(InManager);
    TrainingPage = new(L"Menus") CTrainingPage(InManager);
    ExtrasPage = new(L"Menus") CExtrasMenu(InManager);
}

// CSoloPage::Close
bool CSoloPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        TrainingPage->Close();
        DifficultyPage->Close();
        LoadGamePage->Close();
        ExtrasPage->Close();
        Menu = 0;
        ProfileText = 0;
    }
    return true;
}

// CSoloPage::~CSoloPage
CSoloPage::~CSoloPage()
{
    Close();
    delete LoadGamePage;
    delete DifficultyPage;
    delete TrainingPage;
    delete ExtrasPage;
    LoadGamePage = 0;
    DifficultyPage = 0;
    TrainingPage = 0;
    ExtrasPage = 0;
}

// CSoloPage::Open
bool CSoloPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        LoadGamePage->Open(Manager->FindPackage("Save_Load_PC"));
        DifficultyPage->Open(Manager->FindPackage("Save_Load_PC"));
        TrainingPage->Open(Manager->FindPackage("Save_Load_PC"));
        ExtrasPage->Open(InPackage);
        bResult = true;
        Menu->selectsHovered = true;
    }
    bOpened = bResult;
    return bResult;
}

// CSoloPage::ContinueGame: loads the newest saved game
void CSoloPage::ContinueGame()
{
    CPlayerProfile *Profile = Manager->Profile;
    if (Profile && Profile->SavedGames.Num() > 0)
        ((CProfileManager *)Manager->GetEngine()->m_pProfileManager)->LoadGame(Manager->ProfileName, Profile, 0);
}

// CSoloPage::OnActivate
bool CSoloPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    magma::Id Id = Widget.id; if (Id == SoloMenu) {
        switch (Menu->selected) {
        case Continue:
            ContinueGame();
            break;
        case NewGame:
            DifficultyPage->PrepareNewGame();
            DifficultyPage->Show(true);
            break;
        case LoadGame:
            LoadGamePage->Show(true);
            break;
        case Training:
            TrainingPage->Show(true);
            break;
        case Settings:
            Manager->ShowSettings(true);
            break;
        case Profiles:
            ((CPreGameMenuManager *)Manager)->ShowProfiles(true);
            break;
        case Extras:
            ExtrasPage->Show(true);
            break;
        }
    }
    Manager->bKeyHandled = false;
    return false;
}

// CSoloPage::FindWidgets
bool CSoloPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::SoloPage);
    if (!Page)
        return false;
    magma::Child *Child = Page->FindChild(ProfileNameText);
    if (!Child)
        return false;
    ProfileText = (magma::Text *)Child->content;
    Child = Page->FindChild(SoloMenu);
    if (!Child)
        return false;
    Menu = (magma::List *)Child->content;
    return true;
}

// CSoloPage::OnPageActivated
bool CSoloPage::OnPageActivated(magma::Page *InPage)
{
    if (ProfileText) {
        FString Name = Manager->ProfileName.Caps();
        ProfileText->SetText(*Name);
        UpdateContinue();
    }
    return true;
}

// CSoloPage::SetTexts
void CSoloPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuSolo", L"Title", L"Localization\\PreGame_PC", true);
    FString Label(Localize(L"Misc", L"CurrentProfile", L"Localization\\PreGame_PC", 0, 0, 1));
    Label += L":";
    ((magma::Text *)FindContent(Page, "L_ProfileName"))->SetText(*Label);
    Menu->AddLine(Localize(L"MenuSolo", L"Continue", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"Loadgame", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"NewGame", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"TRAINING", L"TrainingVideos", L"Localization\\PreGameMenus", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"Settings", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"ProfileManagement", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"EXTRAS", L"Localization\\PreGame_PC", 0, 0, 1), 0);
}
