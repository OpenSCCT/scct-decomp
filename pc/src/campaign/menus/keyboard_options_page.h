// keyboard_options_page.h -- the page on which the player chooses the keys of the game
//
// The names are invented, except those of the page and its widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_KEYBOARD_OPTIONS_PAGE_H
#define CAMPAIGN_MENUS_KEYBOARD_OPTIONS_PAGE_H

#include "settings_base_page.h"
#include "widget_access.h"
#include "../input/input.h"

// Takes every key of the player before the menus and the game do.
class CKeyListener {
public:
    virtual ~CKeyListener() {}
    // Returns whether the key is used up.
    virtual UBOOL OnKey(INT Key, INT Action, FLOAT Delta) = 0;
};

// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CKeyManager : public CMenuManager {
public:
    UBOOL GetKeyName(INT Key, FString &Name);           // 0x1d5f20, what the player calls a key
    CKeyListener *&GetKeyListener() { return *(CKeyListener **)(unk_d0 + 0x14); }       // 0xe4
};

// VIEW: part of magma::List, to be joined with list_content.h
class CKeyList : public magma::List {
public:
    // CKeyList::SetLineText: gives a line another text; class and method names are invented
    void SetLineText(short Line, const TCHAR *Text) { lines[Line].text = Text; }        // 0x259b30
};

// What the partner of a co-op game learns about the mouse. The names are invented.
struct FMouseMessage {
    _WORD Number;
    UBOOL bInvert;
    FLOAT Sensitivity;
};

// P_Controls_keyboard: 0xbc bytes. Vtables at VA 0x110e5a28, 0x110e5a10, 0x110e5a04 and 0x110e59fc.
class CKeyboardPage : public CSettingsPage, public CKeyListener {
public:
    CKeyboardPage(CMenuManager *InManager);             // 0x263020
    virtual ~CKeyboardPage();                           // 0x263100
    virtual bool OnActivate(magma::Widget &Widget);     // 0x263cf0
    virtual bool OnEscape(magma::Widget &Widget);       // 0x262980
    virtual bool OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event);        // 0x2643d0
    virtual bool OnPageActivated(magma::Page *InPage);  // 0x2639d0
    virtual bool OnPageDeactivated(magma::Page *InPage);        // 0x262ea0
    virtual bool Open(magma::Package *InPackage);       // 0x2631f0
    virtual bool Close();                               // 0x2628b0
    virtual bool FindWidgets();                         // 0x262b60
    virtual void SetTexts();                            // 0x2627e0
    virtual void Save();                                // 0x262cb0
    virtual void Refresh();                             // 0x264160
    virtual void ShowDefaults();                        // 0x264250
    virtual UBOOL OnKey(INT Key, INT Action, FLOAT Delta);      // 0x263e60

private:
    void StopBinding();                                 // 0x262920
    void MoveFocus(magma::List *From, magma::List *To, magma::Widget *Target, magma::Widget *Source);      // 0x262de0
    void ClearLists();                                  // 0x262e50
    void AddEmptyKeys();                                // 0x262ef0
    void FindKeys(const TCHAR *Command, TArray<INT> &Keys);     // 0x262fb0
    void AddTitle(const TCHAR *Text, bool bLocalize);   // 0x263360
    void AddCommand(const TCHAR *Text, const TCHAR *Command, bool bLocalize);   // 0x2633c0
    void FillLists();                                   // 0x2635f0
    void RemoveKey(INT Key, const FString &Command);    // 0x263a20
    void ShowInvert(UBOOL bInvert);                     // 0x263b80
    void ShowSensitivity(FLOAT Value);                  // 0x263c30
    void ClearKey(CKeyList *List, TArray<INT> *Keys);   // 0x2640f0

    TArray<INT> KeysA;                                  // 0x48, the keys that the lines of the three lists show
    TArray<INT> KeysB;                                  // 0x54
    TArray<INT> KeysC;                                  // 0x60
    TArray<FString> Commands;                           // 0x6c, the command of each key
    magma::Page *Popup;                                 // 0x78, asks for a key
    magma::List *TitleList;                             // 0x7c
    magma::List *NameList;                              // 0x80, each line keeps its command in the place of a material
    CKeyList *ListA;                                    // 0x84
    CKeyList *ListB;                                    // 0x88
    CKeyList *ListC;                                    // 0x8c
    magma::Widget *ItemA;                               // 0x90
    magma::Widget *ItemB;                               // 0x94
    magma::Widget *ItemC;                               // 0x98
    magma::CheckButton *InvertBox;                      // 0x9c
    magma::Text *InvertText;                            // 0xa0
    magma::Slider *Sensitivity;                         // 0xa4
    magma::Text *SensitivityText;                       // 0xa8
    CKeyList *EditedList;                               // 0xac, where the next key goes
    TArray<INT> *EditedKeys;                            // 0xb0
    INT EditedLine;                                     // 0xb4
    INT EditedName;                                     // 0xb8
};

#endif // CAMPAIGN_MENUS_KEYBOARD_OPTIONS_PAGE_H
