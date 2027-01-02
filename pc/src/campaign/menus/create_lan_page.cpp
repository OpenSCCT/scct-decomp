// create_lan_page.cpp -- the page on which the player creates a match in the local network
#include "create_lan_page.h"
#include "account_page_views.h"
#include "lobby_page_views.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../magma/page_stack.h"

UBOOL HostSession(const FMatchSettings *Settings);              // 0x60af0
void SetSessionOpen(BYTE bOpen);                                // 0x5b9a0, a guess

// CCreateLanPage::Open: the name is invented
bool CCreateLanPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = CMenuPage::Open(InPackage);
    if (!bResult)
        return bResult;
    RoomPage->Open(InPackage);
    bOpened = true;
    return true;
}

// CCreateLanPage::SetTexts: the keys are those of the localization files, the name is invented
void CCreateLanPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"CoopCommon", L"CreateCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, CreateLanButton, L"CoopCommon", L"CreateCaption", L"Localization\\PreGame_PC", true);
}

// CCreateLanPage::Close: the name is invented
bool CCreateLanPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        RoomPage->Close();
    }
    return true;
}

// CCreateLanPage::StartNetwork: prepares the program for a match, the name is invented
UBOOL CCreateLanPage::StartNetwork()
{
    if (!IsCoopSessionRunning())
        StartCoopSession(Manager->GetEngine(), 0);
    IsCoopSessionRunning();
    return IsCoopSessionRunning() == 1;
}

// CCreateLanPage::Show: the name is invented
void CCreateLanPage::Show(bool bShow)
{
    if ((bShow && !IsShown()) || (!bShow && IsShown()))
        OptionList->Show(bShow, false, true, false);
    CMenuPage::Show(bShow);
    magma::SelectDefaultWidget(Page);
}

// CCreateLanPage::~CCreateLanPage: the class and its name are invented
CCreateLanPage::~CCreateLanPage()
{
    Close();
    delete RoomPage;
    RoomPage = 0;
    delete OptionList;
    OptionList = 0;
}

// CCreateLanPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CCreateLanPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(CreateLanPage);
    if (!Page)
        return false;
    return OptionList->FindWidgets(Page);
}

// CCreateLanPage::OnPageActivated: the name is invented
bool CCreateLanPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == CreateLanPage)
        StartNetwork();
    return false;
}

// CCreateLanPage::CCreateLanPage: the class and its name are invented
CCreateLanPage::CCreateLanPage(CMenuManager *InManager) : CMenuPage(InManager)
{
    RoomPage = new(L"Menus") CRoomLanPage(InManager);
    OptionList = new(L"Menus") CMatchOptionList(InManager);
}

// CCreateLanPage::CreateMatch: the name is invented
bool CCreateLanPage::CreateMatch()
{
    OptionList->Store(&Settings);
    Manager->GetEngine()->netRole = NETROLE_Host;
    ((CMenuManagerSession *)Manager)->StartSession(false, 0, 0);
    Settings.bOnline = 0;
    bool bCreated = HostSession(&Settings) != 0;
    if (bCreated) {
        SetSessionOpen(true);
        ((UGameEngineSession *)Manager->GetEngine())->InitMultiplayerSession();
        RoomPage->Show(true);
    } else {
        ((CMenuManagerProgress *)Manager)
            ->ShowNotice(0, Localize(L"CoopCommon", L"MainTitleLan", L"Localization\\PreGame_PC", 0, 0, 1),
                         Localize(L"CREATEMATCH", L"CreateFailedMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2, 0);
    }
    OptionList->bStored = 0;
    return bCreated;
}

// CCreateLanPage::OnActivate: the name is invented
bool CCreateLanPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled;
    if (CreateLanButton == Widget.GetId()) {
        CreateMatch();
        bHandled = true;
    } else {
        bHandled = OptionList->OnActivate(Widget);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}
