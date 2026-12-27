// load_game_menu.cpp -- the page for loading a saved game
#include "load_game_menu.h"
#include "load_level_menu.h"
#include "widget_access.h"
#include "../core/app_text.h"

// CLoadGamePage::CLoadGamePage
CLoadGamePage::CLoadGamePage(CMenuManager *InManager)
    : CSaveListPage(InManager, ::LoadGamePage), LevelPage(new(L"Menus") CLoadLevelPage(InManager))
{
}

// CLoadGamePage::Open
bool CLoadGamePage::Open(magma::Package *InPackage)
{
    if (CSaveListPage::Open(InPackage)) {
        LevelPage->Open(InPackage);
        return true;
    }
    return false;
}

// CLoadGamePage::SetTexts
void CLoadGamePage::SetTexts()
{
    CSaveListPage::SetTexts();
    SetWidgetText(Info, "L_Map", L"LOADSAVE", L"MissionInfo", L"Localization\\PreGameMenus", true);
    SetWidgetText(Info, "L_Difficulty", L"LOADSAVE", L"DifficultyInfo", L"Localization\\PreGameMenus", true);
    SetWidgetText(Page, "A_press", L"MenuLoadGame", L"Saves", L"Localization\\PreGame_PC", true);
}

// CLoadGamePage::~CLoadGamePage
CLoadGamePage::~CLoadGamePage()
{
    Close();
    delete LevelPage;
    LevelPage = 0;
}

// CLoadGamePage::OnActivate: a running game asks before it gives way
bool CLoadGamePage::OnActivate(magma::Widget &Widget)
{
    if (CSaveListPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == LoadGameButton || Widget.GetId() == LoadGameList) {
        if (!Manager->GetEngine()->VirtualSlot54()) {
            if (GetSelectedLine() >= 0)
                ShowMessage(MESSAGE_LoadGame, Localize(L"MenuLoadGame", L"Load", L"Localization\\PreGame_PC", 0, 0, 1),
                            Localize(L"MenuLoadGame", L"LoadSaveMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1);
        } else {
            LoadSelectedGame();
        }
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}
