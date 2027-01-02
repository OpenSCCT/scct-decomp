// profile_list_page.cpp -- the page with the list of the profiles
#include "profile_list_page.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../engine/engine.h"
#include "../magma/actions.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id ProfilesPageName;            // P_Profiles
extern const magma::Id ProfileListName;             // Lst_Profiles
extern const magma::Id CreateButtonName;            // B_Create
extern const magma::Id DeleteButtonName;            // B_Delete
extern const magma::Id SelectButtonName;            // B_Select

// CProfilesPage::CProfilesPage: the page P_Profiles; the class name is invented
CProfilesPage::CProfilesPage(CMenuManager *InManager)
    : CMenuPage(InManager), bFilled(false), unk_41(false), Profiles(0), unk_48(-1), unk_4c(-1)
{
    CreatePage = new(L"Menus") CCreateProfilePage(Manager);
}

// CProfilesPage::SetTexts: the texts of the page P_Profiles; class and method names are invented
void CProfilesPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuProfileManagement", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Create", L"Misc", L"Create", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Delete", L"Misc", L"Delete", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Select", L"Misc", L"Select", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Rename", L"MenuProfileManagement", L"Rename", L"Localization\\PreGame_PC", true);
}

// CProfilesPage::Close: forgets the list and closes the other page; class and method names are invented
bool CProfilesPage::Close()
{
    if (bFilled) {
        CMenuPage::Close();
        Profiles = 0;
        unk_41 = false;
        unk_48 = -1;
        unk_4c = -1;
        CreatePage->Close();
        bFilled = false;
    }
    return true;
}

// CProfilesPage::FindWidgets: looks the widgets of the page up by name; class and method names are invented
bool CProfilesPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(ProfilesPageName);
    if (!Page)
        return false;
    magma::Child *Child = FindChild(Page, ProfileListName);
    if (Child) {
        magma::Content *Content = Child->content;
        if (Content) {
            Profiles = (magma::List *)Content;
            return true;
        }
    }
    return false;
}

// CProfilesPage::UseSelectedProfile: false without a selection; class and method names are invented
bool CProfilesPage::UseSelectedProfile()
{
    INT Line = Profiles->selected;
    if (Line == magma::List::None)
        return false;
    FString Name(Profiles->GetLineText(Line));
    if (!((CProfileManager *)Manager->GetEngine()->m_pProfileManager)->IsProfileValid(Name)) {
        ShowMessage(MESSAGE_DamagedProfile,
                    Localize(L"MenuProfileManagement", L"ProfileDamagedTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                    Localize(L"MenuProfileManagement", L"ProfileDamagedMsg", L"Localization\\PreGame_PC", 0, 0, 1),
                    8, 1);
        return true;
    }
    if (!Manager->LoadProfile(Name)) {
        ShowMessage(MESSAGE_DamagedProfile,
                    Localize(L"MenuProfileManagement", L"ProfileDamagedTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                    Localize(L"MenuProfileManagement", L"ProfileDamagedMsg", L"Localization\\PreGame_PC", 0, 0, 1),
                    8, 1);
        return true;
    }
    Manager->VirtualSlot16();
    return true;
}

// CProfilesPage::DeleteSelectedProfile: asks before it deletes; class and method names are invented
bool CProfilesPage::DeleteSelectedProfile(bool bConfirmed)
{
    INT Line = Profiles->selected;
    if (Line == magma::List::None)
        return false;
    if (Profiles->GetLineCount() == 1) {
        Manager->ShowMessage(MESSAGE_LastProfile,
                             Localize(L"MenuProfileManagement", L"MsgBoxTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                             Localize(L"MenuProfileManagement", L"AlwaysHaveProfileMsg", L"Localization\\PreGame_PC", 0,
                                      0, 1),
                             2, 1, 0, L"", L"", 0, 0, 0);
        return false;
    }
    FString Name(Profiles->GetLineText(Line));
    if (!appStricmp(Manager->GetDefaultProfileName(), *Name)) {
        Manager->ShowMessage(MESSAGE_DefaultProfile,
                             Localize(L"MenuProfileManagement", L"MsgBoxTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                             Localize(L"MenuProfileManagement", L"CantDeleteDefaultMsg", L"Localization\\PreGame_PC", 0,
                                      0, 1),
                             2, 1, 0, L"", L"", 0, 0, 0);
        return false;
    }
    if (!bConfirmed) {
        ShowMessage(MESSAGE_DeleteProfile,
                    Localize(L"MenuProfileManagement", L"MsgBoxTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                    Localize(L"MenuProfileManagement", L"DeleteProfileMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1);
    } else if (((CProfileManager *)Manager->GetEngine()->m_pProfileManager)->DeleteProfile(Name)) {
        Profiles->RemoveLine(Line);
        Line++;
        Line = Clamp(Line, 0, Profiles->GetLineCount() - 1);
        Profiles->Select(Line, false, false);
        UseSelectedProfile();
    } else {
        Manager->ShowMessage(MESSAGE_DeleteFailed,
                             Localize(L"MenuProfileManagement", L"MsgBoxTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                             Localize(L"MenuProfileManagement", L"DeleteProfileFailedMsg", L"Localization\\PreGame_PC",
                                      0, 0, 1),
                             2, 1, 0, L"", L"", 0, 0, 0);
    }
    return true;
}

// CProfilesPage::OnMessageAccepted: the player agreed to delete or to create; class and method names are invented
void CProfilesPage::OnMessageAccepted(INT Message)
{
    switch (Message) {
    case MESSAGE_DeleteProfile:
    case MESSAGE_DamagedProfile:
        DeleteSelectedProfile(true);
        break;
    case MESSAGE_CreateProfile:
        CreatePage->Show(true);
        break;
    }
}

// CProfilesPage::OnActivate: takes the button or the line that was chosen; class and method names are invented
bool CProfilesPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bResult = false;
    if (Widget.GetId() == CreateButtonName) {
        CreatePage->Show(true);
        bResult = true;
    } else if (Widget.GetId() == DeleteButtonName) {
        bResult = DeleteSelectedProfile(false);
    } else if (Widget.GetId() == SelectButtonName) {
        bResult = UseSelectedProfile();
        Show(false);
    } else if (Widget.GetId() == ProfileListName) {
        bResult = UseSelectedProfile();
        Show(false);
    }
    Manager->bKeyHandled = bResult;
    return bResult;
}

// CProfilesPage::ListProfiles: fills the list and selects the profile in use; class and method names are invented
void CProfilesPage::ListProfiles()
{
    TArray<FString> Names;
    ((CProfileManager *)Manager->GetEngine()->m_pProfileManager)->ListProfiles(Names);
    const FString &Current = Manager->ProfileName;
    Profiles->Clear();
    INT Selected = 0;
    for (INT i = 0; i < Names.Num(); i++) {
        const FString &Name = Names(i);
        Profiles->AddLine(*Name.Caps(), 0);
        if (!appStricmp(*Current, *Name))
            Selected = i;
    }
    Profiles->Select(Selected, false, false);
}

// CProfilesPage::OnPageActivated: fills the list; class and method names are invented
bool CProfilesPage::OnPageActivated(magma::Page *InPage)
{
    ListProfiles();
    magma::SelectDefaultWidget(Page);
    return true;
}
