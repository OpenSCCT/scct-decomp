// game_type_page.cpp -- the first page: alone, cooperative or against others
#include "game_type_page.h"
#include "map_list.h"
#include "movie_page.h"
#include "network_page.h"
#include "session_calls.h"
#include "solo_page.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/config_cache.h"

// CGameTypePage::Close
bool CGameTypePage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        SoloPage->Close();
        MoviesPage->Close();
        if (OnlinePage)
            OnlinePage->Close();
        bOpened = false;
    }
    return true;
}

// CGameTypePage::OnMessageAccepted
void CGameTypePage::OnMessageAccepted(INT Message)
{
    switch (Message) {
    case MESSAGE_DamagedProfile:
        ((CProfileManager *)Manager->GetEngine()->m_pProfileManager)->DeleteProfile(DamagedProfile);
        break;
    case MESSAGE_StartAdversarial:
        Manager->GetController()->VirtualSlot184(40, 1, 0);
        GStartsVersus = 1;
        break;
    case MESSAGE_DamagedDefaultProfile:
        Manager->CreateDefaultProfile();
        Manager->LoadDefaultProfile();
        Chosen->Show(true);
        break;
    }
}

// CGameTypePage::OnEscape
bool CGameTypePage::OnEscape(magma::Widget &Widget)
{
    Manager->GetController()->VirtualSlot184(40, 0, 0);
    return true;
}

// CGameTypePage::FindWidgets
bool CGameTypePage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::GameTypePage);
    if (!Page)
        return false;
    Menu = (magma::List *)Page->FindChild(GameTypeMenu)->content;
    return true;
}

// CGameTypePage::Open
bool CGameTypePage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        ((magma::Widget *)FindChild(Page, "B_Back"))->SetEnabled(false);
        bResult = true;
        bResult &= SoloPage->Open(InPackage);
        if (OnlinePage)
            bResult &= OnlinePage->Open(Manager->FindPackage("online_PC"));
        bResult &= MoviesPage->Open(InPackage);
        Menu->selectsHovered = true;
        Page->PushHandler(Manager->Movies);
    }
    bOpened = bResult;
    return bResult;
}

// CGameTypePage::CGameTypePage
CGameTypePage::CGameTypePage(CMenuManager *InManager)
    : CMenuPage(InManager), Chosen(0), SoloPage(new(L"Menus") CSoloPage(InManager)),
      MoviesPage(new(L"Menus") CMoviesPage(InManager)), bStarted(false), bSoundPaused(false)
{
    if (((USCMagmaInteractionPREGame *)Manager->Interaction)->m_bNoCoopMenu)
        OnlinePage = 0;
    else
        OnlinePage = new(L"Menus") COnlinePage(InManager);
}

// CGameTypePage::~CGameTypePage
CGameTypePage::~CGameTypePage()
{
    Close();
    delete SoloPage;
    delete MoviesPage;
    delete OnlinePage;
    Chosen = 0;
    SoloPage = 0;
    OnlinePage = 0;
    MoviesPage = 0;
}

// CGameTypePage::LoadLastProfile
bool CGameTypePage::LoadLastProfile()
{
    CProfileManager *Profiles = (CProfileManager *)Manager->GetEngine()->m_pProfileManager;
    FString Name;
    bool bFound = Profiles->GetLastProfile(Name);
    if (!bFound && Manager->HasDefaultProfile()) {
        ShowMessage(MESSAGE_DamagedDefaultProfile, Localize(L"MenuGameType", L"ErrorDefaultProfileTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                    Localize(L"MenuGameType", L"ErrorDefaultProfileMsg", L"Localization\\PreGame_PC", 0, 0, 1), 4, 1);
        return false;
    }
    if (!Manager->HasDefaultProfile()) {
        Manager->CreateDefaultProfile();
        if (!bFound)
            Name = Manager->GetDefaultProfileName();
    }
    if (!Manager->LoadProfile(Name)) {
        DamagedProfile = Name;
        ShowMessage(MESSAGE_DamagedProfile, Localize(L"PROFILES", L"ProfileErrorLoadTitle", L"Localization\\PreGameMenus", 0, 0, 1),
                    Localize(L"PROFILES", L"ProfileErrorLoadMsg", L"Localization\\PreGameMenus", 0, 0, 1), 4, 1);
        return false;
    }
    return true;
}

// CGameTypePage::OnActivate
bool CGameTypePage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    magma::Id Id = Widget.id;
    if (Id == GameTypeMenu) {
        switch (GetLineNumber(Menu, Menu->selected)) {
        case SinglePlayer:
            if (IsCoopSessionRunning())
                EndCoopSession(1);
            Chosen = SoloPage;
            if (LoadLastProfile())
                Chosen->Show(true);
            break;
        case Cooperative:
            if (!((USCMagmaInteractionPREGame *)Manager->Interaction)->m_bNoCoopMenu && OnlinePage) {
                Chosen = OnlinePage;
                if (LoadLastProfile()) {
                    Chosen->Show(true);
                    bStarted = false;
                }
            }
            break;
        case Adversarial:
            ShowMessage(MESSAGE_StartAdversarial, Localize(L"MenuGameType", L"StartAdverserialTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuGameType", L"StartAdverserialMsg", L"Localization\\PreGame_PC", 0, 0, 1), 4, 0);
            break;
        case Credits:
            MoviesPage->SetMovie(CMoviesPage::Credits);
            MoviesPage->Show(true);
            break;
        case ExitGame:
            Manager->GetController()->VirtualSlot184(40, 0, 0);
            break;
        }
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CGameTypePage::OnPageTick: the video and the music start with the first tick
bool CGameTypePage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (!(InPage->id == Page->GetId()))
        return false;
    if (IsShown() && !bStarted && !Manager->GetEngine()->m_bGameStart) {
        bStarted = true;
        Manager->ShowBackVideo(false);
        Manager->GetEngine()->bCanStopVideo = 0;
        {
            CMenuManager *Menus = Manager;
            FString Name(L"back_menu_PC.bik");
            Menus->Movies->Play(Name, false, true, true, false);
        }
        Manager->Movies->SetPage(Page);
        if (bSoundPaused) {
            if (Manager->GetAudio())
                Manager->GetAudio()->VirtualSlot58();
            bSoundPaused = false;
        }
        ((CPreGameMenuManager *)Manager)->StartMusic();
        if (IsSessionRequested() && !((USCMagmaInteractionPREGame *)Manager->Interaction)->m_bNoCoopMenu &&
            OnlinePage) {
            Chosen = OnlinePage;
            if (LoadLastProfile()) {
                Chosen->Show(true);
                bStarted = false;
            }
        }
    }
    return false;
}

