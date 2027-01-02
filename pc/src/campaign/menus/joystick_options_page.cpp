// joystick_options_page.cpp -- the page on which the player chooses a joystick and what its buttons do
#include "joystick_options_page.h"
#include "string_cleanup.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../magma/page_stack.h"

// The names of the pages and their widgets, as numbers.
extern const magma::Id JoystickPageName;            // P_Controls_joystick
extern const magma::Id JoystickPopupName;           // P_Controls_Popup_Joy_Selection
extern const magma::Id JoystickTitleListName;       // Lst_ControlTitles
extern const magma::Id JoystickNameListName;        // Lst_JoyActionNames
extern const magma::Id JoystickKeyListName;         // Lst_JoystickBindings
extern const magma::Id JoystickListName;            // Lst_joysticks
extern const magma::Id JoystickUseBoxName;          // B_UseJoystick
extern const magma::Id JoystickUseValueName;        // L_UseJoystickValue
extern const magma::Id JoystickCatchAllName;        // B_EmptyCatchAllButton
extern const magma::Id JoystickCurrentName;         // B_CurrentJoystick
extern const magma::Id JoystickDisabledImageName;   // I_Black_disable

// VIEW: part of magma::Page, to be joined with magma/area.h: the function that is not expanded here
class CFocusPage : public magma::Area {
public:
    void SetFocused(magma::Widget *Widget);         // 0x431350
};

// CJoystickPage::Close: the class is named after the widget P_Controls_joystick, the method name is invented
bool CJoystickPage::Close()
{
    if (bOpened) {
        CSettingsPage::Close();
        bOpened = false;
        JoystickWidget = 0;
        JoystickList = 0;
        UseBox = 0;
        TitleList = 0;
        NameList = 0;
        KeyList = 0;
    }
    return true;
}

// CJoystickPage::VirtualSlot23: uses the joystick that was used before the page opened, a guess
void CJoystickPage::VirtualSlot23()
{
    UClient *Client = Manager->GetEngine()->Client;
    Client->UseJoystick(bSavedUsed);
    if (Client->IsJoystickUsed() && SavedJoystick != -1)
        Client->SetCurrentJoystick(SavedJoystick);
}

// CJoystickPage::OnEscape: leaves the question for a button, or the page; the name is invented
bool CJoystickPage::OnEscape(magma::Widget &Widget)
{
    bool bHandled = false;
    if (Manager->IsTopPage(Popup)) {
        StopBinding();
        bHandled = true;
    } else if (CSettingsPage::OnEscape(Widget)) {
        return true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CJoystickPage::Open: opens the page once and prepares the question for a button; the name is invented
bool CJoystickPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CSettingsPage::Open(InPackage)) {
        bResult = true;
        JoystickList->SetSelectionFlags(true, true);
        TitleList->enabled = false;
        NameList->enabled = false;
        KeyList->pressesOnDblClick = true;
        Manager->AddCursor(Popup);
        Popup->PushWidgetHandler(CWidgetListener::Handler);
        Popup->PushHandler(CPageListener::Handler);
        Popup->PushWidgetHandler(Manager->SoundHandler);
    }
    bOpened = bResult;
    return bResult;
}

// CJoystickPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CJoystickPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, JoystickPageName);
    if (!Page)
        return false;
    Popup = (magma::Page *)FindArea(Package, JoystickPopupName);
    if (!Popup)
        return false;
    DisabledImage = FindChild(Page, JoystickDisabledImageName);
    JoystickWidget = FindChild(Page, JoystickListName);
    if (!JoystickWidget)
        return false;
    JoystickList = (magma::List *)JoystickWidget->content;
    UseBox = (magma::CheckButton *)FindChild(Page, JoystickUseBoxName);
    if (!UseBox)
        return false;
    NameList = (magma::List *)FindContent(Page, JoystickNameListName);
    TitleList = (magma::List *)FindContent(Page, JoystickTitleListName);
    KeyList = (CKeyList *)FindContent(Page, JoystickKeyListName);
    CatchAll = FindChild(Page, JoystickCatchAllName);
    if (!CatchAll)
        return false;
    JoystickButton = (magma::Widget *)FindChild(Page, JoystickCurrentName);
    if (!JoystickButton)
        return false;
    JoystickName = (magma::ButtonInst *)JoystickButton->content;
    UseText = (magma::Text *)FindContent(Page, JoystickUseValueName);
    if (!UseText)
        return false;
    return true;
}

// CJoystickPage::Save: uses and keeps what the page shows; the name is invented
void CJoystickPage::Save()
{
    UClient *Client = Manager->GetEngine()->Client;
    Client->UseJoystick(bUsed);
    bSavedUsed = bUsed;
    if (bUsed && Joystick >= 0 && Joystick < JoystickList->GetLineCount()) {
        SavedJoystick = Joystick;
        Client->SetCurrentJoystick(Joystick);
        Client->SetJoystickBindings(Joystick, Bindings);
    }
    Manager->GetInteraction()->GetViewport()->VirtualSlot62();
    Client->SaveJoystickConfig();
    bChanged = false;
}

// CJoystickPage::OnPageDeactivated: empties the lists and lets the player use the keys; the name is invented
bool CJoystickPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        ClearLists();
        APlayerController *Controller = Manager->GetController();
        Controller->bBlockInput = false;
        return true;
    }
    return false;
}

// CJoystickPage::CJoystickPage: the class is named after the widget P_Controls_joystick
CJoystickPage::CJoystickPage(CMenuManager *InManager)
    : CSettingsPage(InManager), Popup(0), DisabledImage(0), CatchAll(0), JoystickButton(0), JoystickName(0),
      JoystickWidget(0), JoystickList(0), UseBox(0), UseText(0), TitleList(0), NameList(0), KeyList(0), bUsed(false),
      Joystick(-1), SavedJoystick(-1), bSavedUsed(false)
{
}

// CJoystickPage::~CJoystickPage: the class is named after the widget P_Controls_joystick
CJoystickPage::~CJoystickPage()
{
    Close();
}

// CJoystickPage::UseJoystick: only the page of a used joystick can be changed; the name is invented
void CJoystickPage::UseJoystick(UBOOL bUse)
{
    if (bUse != bUsed)
        bChanged = true;
    bUsed = bUse;
    bool bEnable = false;
    if (bUse)
        bEnable = true;
    DisabledImage->SetVisible(!bEnable);
    UseBox->SetChecked(bEnable);
    ((magma::Widget *)JoystickWidget)->SetEnabled(bEnable);
    JoystickButton->SetEnabled(bEnable);
    ((magma::Widget *)FindChild(Page, JoystickTitleListName))->SetEnabled(bEnable);
    ((magma::Widget *)FindChild(Page, JoystickNameListName))->SetEnabled(bEnable);
    ((magma::Widget *)FindChild(Page, JoystickKeyListName))->SetEnabled(bEnable);
    ((magma::Widget *)FindChild(Page, "Slider_control"))->SetEnabled(bEnable);
    UseText->SetText(bUsed ? Localize(L"MenuSettings", L"YES", L"Localization\\PreGame_PC", 0, 0, 1)
                           : Localize(L"MenuSettings", L"NO", L"Localization\\PreGame_PC", 0, 0, 1));
    Manager->GetEngine()->Client->UseJoystick(bUse);
}

// CJoystickPage::SelectJoystick: shows a joystick and reads what its buttons do; the name is invented
void CJoystickPage::SelectJoystick(INT Index)
{
    if (Index != Joystick)
        bChanged = true;
    Bindings.Reset();
    Joystick = Index;
    if (Index >= 0 && Index < JoystickList->GetLineCount()) {
        JoystickList->Select(Joystick, false, false);
        JoystickName->SetDefaultText(JoystickList->GetLineText(Joystick));
        UClient *Client = Manager->GetEngine()->Client;
        Client->SetCurrentJoystick(Joystick);
        if (JoystickList->GetLineCount() > 0)
            Client->GetJoystickBindings(Joystick, Bindings);
    } else {
        JoystickName->SetDefaultText(L"");
    }
}

// CJoystickPage::OnActivate: does what the button says; the name is invented
bool CJoystickPage::OnActivate(magma::Widget &Widget)
{
    bool bHandled = false;
    if (Manager->IsTopPage(Popup))
        return false;
    if (CSettingsPage::OnActivate(Widget))
        return true;
    if (Widget.GetId() == JoystickCurrentName) {
        JoystickWidget->SetVisible(!JoystickWidget->visible);
        CatchAll->SetVisible(!CatchAll->visible);
        ((CFocusPage *)Page)->SetFocused((magma::Widget *)JoystickWidget);
        bHandled = true;
    } else if (Widget.GetId() == JoystickListName) {
        JoystickWidget->SetVisible(false);
        CatchAll->SetVisible(false);
        ((CFocusPage *)Page)->SetFocused(JoystickButton);
        SelectJoystick(JoystickList->selected);
        ShowKeys();
        bHandled = true;
    } else if (Widget.GetId() == JoystickCatchAllName) {
        JoystickWidget->SetVisible(false);
        CatchAll->SetVisible(false);
    } else if (Widget.GetId() == JoystickUseBoxName) {
        if (UseBox->checked)
            UseJoystick(true);
        else
            UseJoystick(false);
        bHandled = true;
    } else if (Widget.GetId() == JoystickKeyListName) {
        APlayerController *Controller = Manager->GetController();
        Controller->bBlockInput = true;
        magma::SelectDefaultWidget(Popup);
        Manager->ShowPage(Popup, true, false, 0);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CJoystickPage::OnPageActivated: fills the lists, or waits for a button; the name is invented
bool CJoystickPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        FillLists();
        JoystickWidget->SetVisible(false);
        CatchAll->SetVisible(false);
        return true;
    }
    if (InPage->GetId() == Popup->GetId())
        ((CKeyManager *)Manager)->GetKeyListener() = this;
    return false;
}

// CJoystickPage::Refresh: shows the joysticks and which one is in use; the name is invented
void CJoystickPage::Refresh()
{
    UClient *Client = Manager->GetEngine()->Client;
    bUsed = Client->IsJoystickUsed();
    bSavedUsed = bUsed;
    UseJoystick(bUsed);
    TArray<FString> Names;
    JoystickList->Clear();
    if (Client->GetJoystickNames(Names)) {
        for (INT i = 0; i < Names.Num(); i++)
            JoystickList->AddLine(*Names(i), (magma::Material *)0);
    }
    JoystickList->SetLineLimit((BYTE)JoystickList->GetLineCount());
    Joystick = Client->GetCurrentJoystick();
    SavedJoystick = Joystick;
    SelectJoystick(Joystick);
    bChanged = false;
}

// CJoystickPage::ShowDefaults: shows the buttons that the game came with; the name is invented
void CJoystickPage::ShowDefaults()
{
    UClient *Client = Manager->GetEngine()->Client;
    if (JoystickList->GetLineCount() > 0) {
        if (Client->GetDefaultJoystickBindings(Joystick, Bindings))
            ShowKeys();
        else
            Manager->ShowMessage(
                MESSAGE_NoJoystickDefaults,
                Localize(L"MenuSettings", L"JoyDefaultNotFoundTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                Localize(L"MenuSettings", L"JoyDefaultNotFoundMsg", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0, this,
                L"", L"", 0, 0, 0);
        bChanged = true;
    }
}
