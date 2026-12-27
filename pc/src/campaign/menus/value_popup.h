// value_popup.h -- the small page on which the player chooses the value of an option or types a
// text
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_VALUE_POPUP_H
#define CAMPAIGN_MENUS_VALUE_POPUP_H

#include "listeners.h"
#include "../magma/package.h"

namespace magma {
class EditBox;
class List;
}

class CMenuManager;
class CValuePopup;

// Hears what the player chose or typed. Vtable at VA 0x110e6f20.
class COptionListener {
public:
    COptionListener(UBOOL bInAll) : bAll(bInAll) {}
    // The number of the chosen value, or the text that was typed.
    virtual void OnValueChosen(INT Index, INT LineNumber, const FString &Text);
    virtual void OnValueCanceled(INT Index, INT LineNumber, const FString &Text);
    virtual void OnValueSelected(INT Index, INT LineNumber, const FString &Text);

    UBOOL bAll;  // 0x04, an empty text or the value for all others is allowed
};

// Passes the events of the widgets on. Vtable at VA 0x110dae00.
class CValueWidgetHandler : public magma::WidgetHandler {
public:
    DECLARE_MAGMA_ALLOCATION

    CValueWidgetHandler(CValuePopup *InPopup) : Popup(InPopup) {}
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);

    CValuePopup *Popup;
};

// Vtable at VA 0x110dae38.
class CValuePageHandler : public magma::PageHandler {
public:
    DECLARE_MAGMA_ALLOCATION

    CValuePageHandler(CValuePopup *InPopup) : Popup(InPopup) {}
    virtual bool OnActivate(magma::Page *Page);
    virtual bool OnDeactivate(magma::Page *Page);
    virtual bool OnPagePopped(magma::Page *Page, magma::Page *Popped);
    virtual bool OnTick(magma::Page *Page, int Elapsed);

    CValuePopup *Popup;
};

// 0x30 bytes, a part of the menu manager
class CValuePopup {
public:
    CValuePopup(CMenuManager *InManager);                                           // 0x1d4330
    ~CValuePopup();                                                                 // 0x1d4360

    bool Initialize();                                                              // 0x1d61f0
    bool Shutdown();                                                                // 0x1d4370
    // Both open the page. The first offers values, the second asks for a text.
    void Open(const TArray<FString> &Values, INT Selected, COptionListener *InListener);  // 0x1d7880
    void Open(const FString &Text, INT MaxLength, COptionListener *InListener);     // 0x1d9220
    void Close();                                                                   // 0x1d6300
    void Tick(FLOAT DeltaTime);                                                     // 0x1d7a80

    // What the player does on the page.
    void Accept();                                                                  // 0x1d87f0
    void Cancel();                                                                  // 0x1d6b50
    void OnValueSelected();                                                         // 0x1d6c10

private:
    // Where the list has to stand to be in the middle of the screen.
    void GetListPosition(magma::List *InList, magma::Point &Position);              // 0x1d4380

    magma::Page *Page;                              // 0x00, P_OptionPopup
    magma::Child *ListChild;                        // 0x04, LST_Options
    magma::Widget *EditChild;                       // 0x08, L_Option
    magma::List *List;                              // 0x0c
    magma::EditBox *EditBox;                        // 0x10
    magma::Package *Package;                        // 0x14
    CMenuManager *Manager;                          // 0x18
    COptionListener *Listener;                      // 0x1c
    INT LineCount;                                  // 0x20, how many lines the open list shows
    FLOAT Elapsed;                                  // 0x24
    FLOAT LineDelay;                                // 0x28
    UBOOL bInitialized;                             // 0x2c
};

#endif // CAMPAIGN_MENUS_VALUE_POPUP_H
