// difficulty_menu.cpp -- the page that asks for the difficulty before a game starts
#include "difficulty_menu.h"
#include "widget_access.h"
#include "../core/app_text.h"

// CDifficultyPage::CDifficultyPage
CDifficultyPage::CDifficultyPage(CMenuManager *InManager)
    : CMenuPage(InManager), Difficulties(0), Mode(0), MapIndex(0), bPrepared(false)
{
}

// CDifficultyPage::Close
bool CDifficultyPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Difficulties = 0;
        Mode = 0;
        bPrepared = false;
        bOpened = false;
    }
    return true;
}

// CDifficultyPage::PrepareNewGame
void CDifficultyPage::PrepareNewGame()
{
    Mode = StartsNewGame;
    MapIndex = 0;
    bPrepared = true;
}

// CDifficultyPage::PrepareMap
void CDifficultyPage::PrepareMap(INT InMapIndex)
{
    MapIndex = InMapIndex;
    Mode = StartsMap;
    bPrepared = true;
}

// CDifficultyPage::OnMessageAccepted
void CDifficultyPage::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_StartFailed)
        Show(false);
}

// CDifficultyPage::~CDifficultyPage
CDifficultyPage::~CDifficultyPage()
{
    Close();
}

// CDifficultyPage::Open
bool CDifficultyPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        Difficulties->SetSelectionFlags(true, true);
        Difficulties->pressesOnDblClick = true;
        Difficulties->Select(1, false, false);
        bResult = true;
    }
    bOpened = bResult;
    return bResult;
}

// CDifficultyPage::OnPageDeactivated
bool CDifficultyPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId() && bPrepared) {
        bPrepared = false;
        return true;
    }
    return false;
}

// CDifficultyPage::FindWidgets
bool CDifficultyPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::DifficultyPage);
    if (!Page)
        return false;
    magma::Child *Child = Page->FindChild(DifficultyList);
    if (!Child)
        return false;
    Difficulties = (magma::List *)Child->content;
    return true;
}

// CDifficultyPage::SetTexts
void CDifficultyPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuNewGame", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Select", L"Misc", L"Select", L"Localization\\PreGame_PC", true);
    Difficulties->Clear();
    Difficulties->AddLine(Localize(L"OPTIONSVALUE", *FString::Printf(L"Difficulty[%i]", 1),
                                   L"Localization\\PreGameMenus", 0, 0, 1), 0);
    Difficulties->AddLine(Localize(L"OPTIONSVALUE", *FString::Printf(L"Difficulty[%i]", 2),
                                   L"Localization\\PreGameMenus", 0, 0, 1), 0);
    Difficulties->AddLine(Localize(L"OPTIONSVALUE", *FString::Printf(L"Difficulty[%i]", 3),
                                   L"Localization\\PreGameMenus", 0, 0, 1), 0);
}

// CDifficultyPage::StartGame
void CDifficultyPage::StartGame(INT Difficulty)
{
    if (Difficulty <= 0 || Difficulty >= 4)
        Difficulty = 2;
    if (Mode <= 0 || Mode >= 4)
        Mode = StartsMap;
    CPlayerProfile *Profile = Manager->Profile;
    if (Profile) {
        UBOOL bStarted = 0;
        if (Mode == StartsNewGame && MapIndex == 0)
            bStarted = ((CProfileManager *)Manager->GetEngine()->m_pProfileManager)->StartNewGame(Manager->ProfileName, Profile, Difficulty);
        else if (Mode == StartsMap)
            bStarted = ((CProfileManager *)Manager->GetEngine()->m_pProfileManager)->StartMap(Manager->ProfileName, Profile, MapIndex, 2, Difficulty);
        if (!bStarted)
            ShowMessage(MESSAGE_StartFailed,
                        Localize(L"MenuNewGame", L"ErrorTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuNewGame", L"ErrorMsg", L"Localization\\PreGame_PC", 0, 0, 1), 2, 1);
        bPrepared = false;
    }
}

// CDifficultyPage::OnActivate
bool CDifficultyPage::OnActivate(magma::Widget &Widget)
{
    if (!bPrepared)
        return false;
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == DifficultyList || Widget.GetId() == SelectButton) {
        INT Difficulty = 0;
        switch (Difficulties->selected) {
        case 0:
            Difficulty = 1;
            break;
        case 1:
            Difficulty = 2;
            break;
        case 2:
            Difficulty = 3;
            break;
        }
        StartGame(Difficulty);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}
