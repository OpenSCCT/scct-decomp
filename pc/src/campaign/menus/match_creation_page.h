// match_creation_page.h -- the page on which the player makes a match for the lobby
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_MATCH_CREATION_PAGE_H
#define CAMPAIGN_MENUS_MATCH_CREATION_PAGE_H

#include "chat_page.h"
#include "match_option_list.h"
#include "match_settings.h"
#include "player_menus.h"

// P_OnlineCreate: 0x990 bytes, the base class CMenuPage from 0x950 on.
class CMatchCreationPage : public CConnectedPage {
public:
    CMatchCreationPage(CMenuManager *InManager);
    virtual ~CMatchCreationPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPagePushed(magma::Page *InPage, magma::Page *Pushed);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();

    TArray<FString> FriendMenuTexts;                // 0x08
    TArray<FString> PlayerMenuTexts;                // 0x14
    CPlayerMenu PlayerMenu;                         // 0x20
    CFriendMenu FriendMenu;                         // 0x2c
    CMenuPage *RoomPage;                            // 0x38, appears when the match is made
    CMatchOptionList *OptionList;                   // 0x3c
    FMatchSettings Settings;                        // 0x40
    INT unk_90c[14];
    bool bChatEnabled;                              // 0x944
    bool unk_945;
    CChatNameStyle NameStyle;                       // 0x948
};

#endif // CAMPAIGN_MENUS_MATCH_CREATION_PAGE_H
