// options_pages.cpp -- the five pages with the settings, which the menus open and close together
#include "options_pages.h"

// COptionsMenu::COptionsMenu: makes the five pages; the class name is invented
COptionsMenu::COptionsMenu(CMenuManager *InManager) : Manager(InManager)
{
    DisplayPage = new(L"Menus") CDisplaySettingsPage(InManager);
    SoundPage = new(L"Menus") CSoundSettingsPage(InManager);
    KeyboardPage = new(L"Menus") CKeyboardPage(InManager);
    GraphicsPage = new(L"Menus") CGraphicsOptionsPage(InManager);
    JoystickPage = new(L"Menus") CJoystickPage(InManager);
    bOpened = false;
}

// COptionsMenu::Close: closes the pages except the one of the joystick; class and method names are invented
bool COptionsMenu::Close()
{
    if (bOpened) {
        DisplayPage->Close();
        SoundPage->Close();
        KeyboardPage->Close();
        GraphicsPage->Close();
        bOpened = false;
    }
    return true;
}

// COptionsMenu::IsShown: whether one of the pages is in front; class and method names are invented
bool COptionsMenu::IsShown()
{
    bool bShown = false;
    if (DisplayPage->IsShown() || SoundPage->IsShown() || KeyboardPage->IsShown() || GraphicsPage->IsShown()
        || JoystickPage->IsShown())
        bShown = true;
    return bShown;
}

// COptionsMenu::Apply: applies the changes of the joystick page; class and method names are invented
void COptionsMenu::Apply()
{
    if (JoystickPage->IsChanged())
        JoystickPage->VirtualSlot23();
}

// COptionsMenu::DisableDisplayButton: blocks the way to the display settings; class and method names are invented
void COptionsMenu::DisableDisplayButton(magma::Page *Page)
{
    if (Page) {
        magma::Widget *Button = (magma::Widget *)FindChild(Page, "B_Display");
        if (Button)
            Button->SetEnabled(false);
    }
}

// COptionsMenu::LoadSettings: shows the settings in use on every page; class and method names are invented
void COptionsMenu::LoadSettings()
{
    UGameEngine *Engine = Manager->GetEngine();
    if (!(Engine->bMultiplayer && Engine->bOnline)) {
        DisplayPage->Refresh();
        GraphicsPage->Refresh();
    }
    SoundPage->Refresh();
    KeyboardPage->Refresh();
    JoystickPage->Refresh();
}

// COptionsMenu::SaveSettings: uses and keeps what was changed; class and method names are invented
void COptionsMenu::SaveSettings()
{
    bool bSave = false;
    UGameEngine *Engine = Manager->GetEngine();
    if (!(Engine->bMultiplayer && Engine->bOnline)) {
        if (DisplayPage->IsChanged()) {
            bSave = true;
            DisplayPage->Save();
        }
        if (GraphicsPage->IsChanged()) {
            bSave = true;
            GraphicsPage->Save();
        }
    }
    if (SoundPage->IsChanged()) {
        bSave = true;
        SoundPage->Save();
    }
    bool bKeys = false;
    if (KeyboardPage->IsChanged()) {
        bSave = true;
        KeyboardPage->Save();
        bKeys = true;
    }
    if (JoystickPage->IsChanged()) {
        bSave = true;
        JoystickPage->Save();
        bKeys = true;
    }
    Engine = Manager->GetEngine();
    if (Engine->bMultiplayer && Engine->bOnline && bKeys)
        Manager->VirtualSlot17();
    if (bSave)
        GPCGameOptions->SaveConfig();
}

// COptionsMenu::AreSettingsChanged: whether a page has changes to save; class and method names are invented
UBOOL COptionsMenu::AreSettingsChanged()
{
    UGameEngine *Engine = Manager->GetEngine();
    if (Engine->bMultiplayer && Engine->bOnline)
        return SoundPage->IsChanged() || KeyboardPage->IsChanged() || JoystickPage->IsChanged();
    return DisplayPage->IsChanged() || SoundPage->IsChanged() || KeyboardPage->IsChanged()
        || GraphicsPage->IsChanged() || JoystickPage->IsChanged();
}

// COptionsMenu::ShowFirstPage: shows the page that the player sees first; class and method names are invented
void COptionsMenu::ShowFirstPage()
{
    if (!IsCoopGame()) {
        DisplayPage->Show(true);
    } else {
        DisableDisplayButton(KeyboardPage->Page);
        DisableDisplayButton(SoundPage->Page);
        DisableDisplayButton(JoystickPage->Page);
        KeyboardPage->Show(true);
    }
}

// COptionsMenu::Show: shows the first page or leaves the one in front; class and method names are invented
void COptionsMenu::Show(bool bShow)
{
    if (bShow) {
        if (!IsShown())
            ShowFirstPage();
    } else if (IsShown()) {
        if (GraphicsPage->IsShown())
            GraphicsPage->Show(false);
        else if (DisplayPage->IsShown())
            DisplayPage->Show(false);
        else if (SoundPage->IsShown())
            SoundPage->Show(false);
        else if (KeyboardPage->IsShown())
            KeyboardPage->Show(false);
        else if (JoystickPage->IsShown())
            JoystickPage->Show(false);
    }
}
