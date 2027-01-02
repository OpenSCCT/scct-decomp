// chat_page.h -- what the pages with a chat have in common
//
// The names are invented, except those of the widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_CHAT_PAGE_H
#define CAMPAIGN_MENUS_CHAT_PAGE_H

#include "account_page_views.h"
#include "../game/player/echelon_player_controller.h"
#include "../magma/edit_box.h"
#include "../magma/fonts.h"
#include "../magma/slider_content.h"

// The chat of the session.
bool HasChatMessage();                                          // 0x635c0
void ReceiveChatMessage(FString &Message);                      // 0x656b0
void SendChatMessage(const FString &Message);                   // 0x65660

// Shows the name in front of each message in bold italics. Vtable at VA 0x110e2254.
class CChatNameStyle : public magma::TextObserver {
public:
    ~CChatNameStyle() {}

    virtual void BeginText(const magma::TextStyle &Style, bool bRestart) {}
    virtual void BeginLink(const magma::TextStyle &Style, bool bRestart) { SetMarked(Style, true); }
    virtual void EndLink(const magma::TextStyle &Style, bool bRestart) { SetMarked(Style, false); }

private:
    // The text that is drawn hands out its own style, so a change shows at once.
    static void SetMarked(const magma::TextStyle &Style, bool bMarked)
    {
        const_cast<magma::TextStyle &>(Style).bold = bMarked;
        const_cast<magma::TextStyle &>(Style).italics = bMarked;
    }
};

// Vtables at VA 0x110e3234, 0x110e31e8, 0x110e31cc and 0x110e31c0. 0x24 bytes and the virtual base class.
class CChatPage : public virtual CMenuPage {
public:
    CChatPage(CMenuManager *InManager);
    virtual ~CChatPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();

    virtual void SendText();
    virtual void HoldChat();
    virtual void ReleaseChat();

protected:
    void ClearText();
    void AddText(const FString &Message);

    AEPlayerController *GetPlayerController() { return (AEPlayerController *)Manager->GetController(); }

    CEditText *ChatInput;                           // 0x08
    magma::Text *ChatText;                          // 0x0c
    magma::Content *SendButton;                     // 0x10
    magma::Slider *ChatSlider;                      // 0x14
    CChatNameStyle NameStyle;                       // 0x18
    FLOAT HoldTime;                                 // 0x1c, no message is shown or sent as long as it is above zero
    bool bUsesAccountName;                          // 0x20
};

#endif // CAMPAIGN_MENUS_CHAT_PAGE_H
