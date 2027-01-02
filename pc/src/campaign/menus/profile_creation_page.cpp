// profile_creation_page.cpp -- the page on which the player names a new profile
#include "profile_creation_page.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/fstring_inline.h"
#include "../game/objects/player_info.h"
#include "../game/player/echelon_player_controller.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id CreateProfilePageName;       // P_CreateProfile
extern const magma::Id ProfileNameBoxName;          // E_Input
extern const magma::Id CreateProfileButtonName;     // B_Create

bool IsFileNameKey(const magma::KeyEvent &Event);   // 0x1d4b10

// CCreateProfilePage::CCreateProfilePage: the page P_CreateProfile; the class name is invented
CCreateProfilePage::CCreateProfilePage(CMenuManager *InManager) : CMenuPage(InManager), NameBox(0)
{
}

// CCreateProfilePage::Open: opens the page and limits what can be typed; class and method names are invented
bool CCreateProfilePage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        NameBox->filter = IsFileNameKey;
        NameBox->limit = 29;
        bResult = true;
    }
    bOpened = bResult;
    return bResult;
}

// CCreateProfilePage::SetTexts: the texts of the page P_CreateProfile; class and method names are invented
void CCreateProfilePage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuCreateProfile", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Instruction", L"MenuCreateProfile", L"Instruction", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Create", L"Misc", L"Create", L"Localization\\PreGame_PC", true);
}

// CCreateProfilePage::Close: forgets the widgets; class and method names are invented
bool CCreateProfilePage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        NameBox = 0;
        bOpened = false;
    }
    return true;
}

// CCreateProfilePage::~CCreateProfilePage: closes the page; the class name is invented
CCreateProfilePage::~CCreateProfilePage()
{
    CCreateProfilePage::Close();
}

// CCreateProfilePage::OnPageDeactivated: the game hears the keys again; class and method names are invented
bool CCreateProfilePage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == CreateProfilePageName) {
        APlayerController *Controller = Manager->GetController();
        if (Controller) {
            Controller->bBlockInput = 0;
            Controller->translateMagmaKeys = 1;
            return true;
        }
    }
    return false;
}

// CCreateProfilePage::FindWidgets: looks the widgets of the page up by name; class and method names are invented
bool CCreateProfilePage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(CreateProfilePageName);
    if (!Page)
        return false;
    NameBox = (magma::EditBox *)Page->FindChild(ProfileNameBoxName)->content;
    return true;
}

// CCreateProfilePage::CreateProfile: makes the profile and loads it; class and method names are invented
void CCreateProfilePage::CreateProfile()
{
    FString Name;
    if (!GetTypedName(Name))
        return;
    CProfileManager *Profiles = (CProfileManager *)Manager->GetEngine()->m_pProfileManager;
    if (Profiles->HasProfile(Name)) {
        ShowMessage(MESSAGE_ProfileExists, Localize(L"PROFILES", L"Profiles", L"Localization\\PreGameMenus", 0, 0, 1),
                    Localize(L"PROFILES", L"ProfileExistsMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1);
        return;
    }
    if (Profiles->CreateProfile(Name)) {
        if (Manager->LoadProfile(Name)) {
            AEPlayerController *Player = (AEPlayerController *)Manager->GetController();
            Player->playerInfo->PlayerName = Name;
            Show(false);
            return;
        }
        ShowMessage(MESSAGE_DamagedProfile,
                    Localize(L"PROFILES", L"ProfileErrorLoadTitle", L"Localization\\PreGameMenus", 0, 0, 1),
                    Localize(L"PROFILES", L"ProfileErrorLoadMsg", L"Localization\\PreGameMenus", 0, 0, 1), 4, 1);
    }
}

// CCreateProfilePage::DeleteProfile: deletes the profile with the typed name; class and method names are invented
void CCreateProfilePage::DeleteProfile()
{
    FString Name;
    check(Manager);
    if (GetTypedName(Name))
        ((CProfileManager *)Manager->GetEngine()->m_pProfileManager)->DeleteProfile(Name);
}

// CCreateProfilePage::OnPageActivated: the page hears the keys, with an empty name; names are invented
bool CCreateProfilePage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == CreateProfilePageName) {
        APlayerController *Controller = Manager->GetController();
        Controller->bBlockInput = 1;
        Controller->translateMagmaKeys = 0;
        NameBox->SetText(L"");
        return true;
    }
    return false;
}

// CCreateProfilePage::OnActivate: the button or the end of the name makes the profile; names are invented
bool CCreateProfilePage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == ProfileNameBoxName || Widget.GetId() == CreateProfileButtonName) {
        CreateProfile();
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CCreateProfilePage::OnMessageAccepted: makes a profile that cannot be read again; names are invented
void CCreateProfilePage::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_DamagedProfile) {
        DeleteProfile();
        CreateProfile();
    }
}
