// match_filter_page.h -- the page on which the player says what matches he looks for
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_MATCH_FILTER_PAGE_H
#define CAMPAIGN_MENUS_MATCH_FILTER_PAGE_H

#include "chat_page.h"
#include "match_option_list.h"
#include "player_menus.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id FilterPage;                  // P_OnlineQuickMatchFilter
extern const magma::Id FilterSearchButton;          // B_Search
extern const magma::Id FilterChatBox;               // L_Chat
extern const magma::Id FilterSendButton;            // B_Send
extern const magma::Id FilterChatArea;              // A_ChatDisplay
extern const magma::Id FilterChatSlider;            // Slider_chat
extern const magma::Id FilterGroupButton;           // B_Player
extern const magma::Id FilterGroupList;             // Lst_players
extern const magma::Id FilterPlayerList;            // Lst_ListItem
extern const magma::Id FilterCatchAllButton;        // B_EmptyCatchAllButton

// 0xbc bytes, the base class CMenuPage from 0x7c on. Vtables at VA 0x110e23b8, 0x110e23a0 and 0x110e2394.
class CMatchFilterPage : public CConnectedPage {
public:
    CMatchFilterPage(CMenuManager *InManager);
    virtual ~CMatchFilterPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPagePushed(magma::Page *InPage, magma::Page *Pushed);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    // Lists the players of the lobby or the friends, whichever the player chose.
    void ShowGroup(bool bLobby);
    void EnableChat(bool bEnable);                  // 0x244990
    void AddChatText(const TCHAR *Text);

    // What the online service calls. Context is the page.
    static void AddPlayer(void *Context, const ANSICHAR *Name, INT InLobby);
    static void RemovePlayer(void *Context, const ANSICHAR *Name, INT InLobby);
    static void SetFriendState(void *Context, const ANSICHAR *Name, INT State);
    static void ReceiveChat(void *Context, const ANSICHAR *Name, const ANSICHAR *Text);

    CChatNameStyle NameStyle;                       // 0x08
    TArray<FString> FriendMenuTexts;                // 0x0c
    TArray<FString> PlayerMenuTexts;                // 0x18
    CPlayerMenu PlayerMenu;                         // 0x24
    CFriendMenu FriendMenu;                         // 0x30
    CEditText *ChatInput;                           // 0x3c
    magma::Widget *ChatWidget;                      // 0x40
    magma::Widget *SendButton;                      // 0x44
    magma::Text *ChatText;                          // 0x48
    magma::Child *ChatSliderWidget;                 // 0x4c
    magma::Slider *ChatSlider;                      // 0x50
    magma::Child *CatchAll;                         // 0x54, behind the open list of groups
    magma::ButtonInst *GroupButton;                 // 0x58
    magma::Child *GroupWidget;                      // 0x5c
    magma::List *GroupList;                         // 0x60, the lobby and the friends
    magma::List *PlayerList;                        // 0x64
    bool bChatEnabled;                              // 0x68
    INT Lobby;                                      // 0x6c

public:
    bool bSearchAtOnce;                             // 0x70, a match is joined without showing the others
    bool bFilterChosen;                             // 0x71

private:
    CMatchOptionList *OptionList;                   // 0x74
};

#endif // CAMPAIGN_MENUS_MATCH_FILTER_PAGE_H
