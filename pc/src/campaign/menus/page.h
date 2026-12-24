// page.h -- what the pages of the menus have in common
//
// The names are invented, except those of the widgets and pages, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_PAGE_H
#define CAMPAIGN_MENUS_PAGE_H

#include "menu_manager.h"
#include "../magma/instances.h"
#include "../magma/list_content.h"
#include "../magma/text.h"

// The box that tells what the widget under the mouse is for.
class CWidgetHint {
public:
    CWidgetHint(CMenuManager *InManager);
    ~CWidgetHint();

    bool Open(magma::Page *InPage);
    bool Close();
    void Hide();
    void ShowAt(const magma::Point &Position);
    void ShowUnder(magma::Widget &Widget);
    void SetText(const TCHAR *InText);

    CMenuManager *Manager;
    magma::Page *Page;
    magma::Child *OverArea;
    magma::AreaInst *Instance;
    magma::Area *Area;
    magma::Text *Text;
    bool bOpened;

private:
    bool FindWidgets();
};

// Hears what the player chose in a message box, by the number of the message.
class CMessageListener {
public:
    virtual void OnMessageAccepted(INT Message) {}
    virtual void OnMessageCanceled(INT Message) {}
    virtual void OnMessageKey(INT Message, const magma::KeyEvent &Event, bool bDown) {}
};

// A page of the menus. Vtables at VA 0x110e6000, 0x110e5fe8 and 0x110e5fdc.
class CMenuPage : public CMenuListener, public CMessageListener {
public:
    CMenuPage(CMenuManager *InManager);
    virtual ~CMenuPage();
    // CWidgetListener
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnMouseEnter(magma::Widget &Widget);
    virtual bool OnMouseLeave(magma::Widget &Widget);
    // CPageListener
    virtual bool OnPagePushed(magma::Page *InPage, magma::Page *Pushed);
    virtual bool OnPagePopped(magma::Page *InPage, magma::Page *Popped);

    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool IsShown();
    virtual bool FindWidgets() = 0;
    virtual void SetTexts() {}

    // Shows a message box and hears the answer.
    __forceinline void ShowMessage(INT Message, const FString &Title, const FString &Text, INT Buttons, INT DefaultButton,
                     const FString &AcceptText = L"", const FString &CancelText = L"")
    {
        Manager->ShowMessage(Message, Title, Text, Buttons, DefaultButton, this, AcceptText, CancelText, 0, 0, 0);
    }

    CMenuManager *Manager;
    CWidgetHint Hint;
    magma::Package *Package;
    magma::Page *Page;
    bool bOpened;
};

#endif // CAMPAIGN_MENUS_PAGE_H
