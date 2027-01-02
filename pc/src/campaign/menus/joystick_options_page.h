// joystick_options_page.h -- the page on which the player chooses a joystick and what its buttons do
//
// The names are invented, except those of the widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_JOYSTICK_OPTIONS_PAGE_H
#define CAMPAIGN_MENUS_JOYSTICK_OPTIONS_PAGE_H

#include "keyboard_options_page.h"
#include "../engine/client.h"
#include "../engine/engine.h"
#include "../engine/input_key.h"

// P_Controls_joystick: 0xa0 bytes. Vtables at VA 0x110e45c8, 0x110e45b0, 0x110e45a4 and 0x110e459c.
// VIEW: the full class, to be joined with options_pages.h
class CJoystickPage : public CSettingsPage, public CKeyListener {
public:
    CJoystickPage(CMenuManager *InManager);
    virtual ~CJoystickPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();                            // 0x258e40
    virtual void Save();
    virtual void Refresh();
    virtual void ShowDefaults();
    virtual void VirtualSlot23();
    virtual UBOOL OnKey(INT Key, INT Action, FLOAT Delta);      // 0x25a7c0

private:
    enum { MESSAGE_NoJoystickDefaults = 920 };

    void StopBinding();
    INT GetButton(INT Key);
    EInputKey FindKey(const TCHAR *Command);
    void ClearLists();
    void AddEmptyKey();
    void AddCommand(const TCHAR *Text, const TCHAR *Command);
    void AddTitle(const TCHAR *Text);
    void ShowKeys();
    void FillLists();
    void UseJoystick(UBOOL bUse);
    void SelectJoystick(INT Index);
    void RemoveKey(INT Key, const FString &Command);

    TArray<FString> Bindings;                           // 0x48, the command of each button
    TArray<EInputKey> Keys;                             // 0x54, the key of each line
    magma::Page *Popup;                                 // 0x60, asks for a button
    magma::Child *DisabledImage;                        // 0x64, covers the page while no joystick is used
    magma::Child *CatchAll;                             // 0x68, behind the open list of joysticks
    magma::Widget *JoystickButton;                      // 0x6c, opens the list of joysticks
    magma::ButtonInst *JoystickName;                    // 0x70
    magma::Child *JoystickWidget;                       // 0x74
    magma::List *JoystickList;                          // 0x78
    magma::CheckButton *UseBox;                         // 0x7c
    magma::Text *UseText;                               // 0x80
    magma::List *TitleList;                             // 0x84
    magma::List *NameList;                              // 0x88, each line keeps its command in the place of a material
    CKeyList *KeyList;                                  // 0x8c
    UBOOL bUsed;                                        // 0x90
    INT Joystick;                                       // 0x94
    INT SavedJoystick;                                  // 0x98
    UBOOL bSavedUsed;                                   // 0x9c
};

#endif // CAMPAIGN_MENUS_JOYSTICK_OPTIONS_PAGE_H
