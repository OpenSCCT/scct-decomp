// message_popup.h -- the message box of the menus and the messages that wait for it
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_MESSAGE_POPUP_H
#define CAMPAIGN_MENUS_MESSAGE_POPUP_H

#include "listeners.h"
#include "../magma/package.h"
#include "../magma/text.h"

class CMenuManager;
class CMessageListener;
class CMessagePopup;

// Which buttons a message has.
enum EMessageButtons {
    MB_None = 1,
    MB_Accept = 2,
    MB_AcceptCancel = 4,
    MB_YesNo = 8,
    MB_Cancel = 16,
    MB_HasCancel = MB_AcceptCancel | MB_YesNo | MB_Cancel
};

// One message: 0x44 bytes
struct CMenuMessage {
    CMenuMessage(INT InMessage, const FString &InTitle, const FString &InText, INT InButtons,
                 INT InPriority,
                 CMessageListener *InListener, const FString &InAcceptText,
                     const FString &InCancelText,
                 bool bInTakesKeys, bool bInTopLevel, bool bInHidesScreen);       // 0x1d6aa0

    INT Message;                                    // 0x00
    FString Title;                                  // 0x04
    FString Text;                                   // 0x10
    INT Buttons;                                    // 0x1c
    INT Priority;                                   // 0x20, the highest is shown
    CMessageListener *Listener;                     // 0x24
    FString AcceptText;                             // 0x28
    FString CancelText;                             // 0x34
    bool bTakesKeys;  // 0x40, the listener hears every key and no button works
    bool bTopLevel;                                 // 0x41, nothing of the pages below is active
    bool bHidesScreen;                              // 0x42
};

// Passes the events of the widgets on. Vtable at VA 0x110dad9c.
class CMessageWidgetHandler : public magma::WidgetHandler {
public:
    DECLARE_MAGMA_ALLOCATION

    CMessageWidgetHandler(CMessagePopup *InPopup) : Popup(InPopup) {}
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event);
    virtual bool OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event);
    virtual bool OnMouseEnter(magma::Widget &Widget);

    CMessagePopup *Popup;
};

// Vtable at VA 0x110dadd4.
class CMessagePageHandler : public magma::PageHandler {
public:
    DECLARE_MAGMA_ALLOCATION

    CMessagePageHandler(CMessagePopup *InPopup) : Popup(InPopup) {}
    virtual bool OnActivate(magma::Page *Page);
    virtual bool OnDeactivate(magma::Page *Page);
    virtual bool OnPagePopped(magma::Page *Page, magma::Page *Popped);
    virtual bool OnTick(magma::Page *Page, int Elapsed);

    CMessagePopup *Popup;
};

// Vtable at VA 0x110dadec.
class CMessageDrawHandler : public magma::DrawHandler {
public:
    DECLARE_MAGMA_ALLOCATION

    CMessageDrawHandler(CMessagePopup *InPopup) : Popup(InPopup) {}
    virtual bool OnDraw(magma::Child *Child);
    virtual bool VirtualSlot2(magma::Child *Child);

    CMessagePopup *Popup;
};

// Shows the message with the highest priority. 0x58 bytes, a part of the menu manager.
class CMessagePopup {
public:
    CMessagePopup();                                                                // 0x1d8310
    ~CMessagePopup();                                                               // 0x1d8790

    bool Initialize(CMenuManager *InManager);                                       // 0x1d53f0
    bool Shutdown();                                                                // 0x1d8360
    bool Add(INT Message, const FString &Title, const FString &InText, INT Buttons, INT Priority,
             CMessageListener *Listener, const FString &AcceptText, const FString &CancelText,
             bool bTakesKeys, bool bTopLevel, bool bHidesScreen);                 // 0x1da520
    void Remove(INT Message);                                                       // 0x1d9f50
    void RemoveAll();                                                               // 0x1da050
    bool HasMessage(INT Message);                                                   // 0x1d55b0
    // The number of the message on the screen, or -1.
    INT GetShownMessage();                                                          // 0x1d55e0
    void SetText(INT Message, const FString &InText);                               // 0x1d8ce0
    // What the buttons do with the message on the screen.
    void AcceptMessage();                                                           // 0x1da1f0
    void CancelMessage();                                                           // 0x1da2d0
    // Gives a key to the listener of the message.
    void OnKey(bool bDown, const magma::KeyEvent &Event);                           // 0x1d5600

    magma::Page *GetPage() const { return Page; }
    CMenuManager *GetManager() const { return Manager; }

private:
    void Fill(CMenuMessage *Message);                                               // 0x1d8e00
    void Show(CMenuMessage *Message);                                               // 0x1d9e10
    void CloseShown();                                                              // 0x1d9e50

    magma::Page *Page;                              // 0x00, P_MsgBox
    magma::Package *Package;                        // 0x04
    CMenuManager *Manager;                          // 0x08
    magma::Widget *Accept;                          // 0x0c, B_OK
    magma::Widget *AcceptAlone;                     // 0x10, B_OKALONE
    magma::Widget *Cancel;                          // 0x14, B_CANCEL
    magma::Text *Title;                             // 0x18, L_Title
    magma::Text *Text;                              // 0x1c, L_MSG
    magma::Child *Box;                              // 0x20, A_MsgBox
    TArray<CMenuMessage *> Messages;                // 0x24, the one on the screen comes last
    bool bInitialized;                              // 0x30
    bool bShown;                                    // 0x31
    FString KeyHelp;  // 0x34, pairs of a joystick button and a key of the texts
    FString unk_40;
    FString unk_4c;
};

#endif // CAMPAIGN_MENUS_MESSAGE_POPUP_H
