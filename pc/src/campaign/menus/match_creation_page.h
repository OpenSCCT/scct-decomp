// match_creation_page.h -- the page on which the player makes a match for the lobby
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_MATCH_CREATION_PAGE_H
#define CAMPAIGN_MENUS_MATCH_CREATION_PAGE_H

#include "chat_page.h"
#include "match_option_list.h"
#include "match_settings.h"
#include "player_menus.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id CreateOnlinePage;            // P_OnlineCreate
extern const magma::Id CreateOnlineButton;          // B_LoadGame
extern const magma::Id CreateOnlineSendButton;      // B_Send
extern const magma::Id CreateOnlineChatBox;         // L_Chat
extern const magma::Id CreateOnlineChatArea;        // A_ChatDisplay
extern const magma::Id CreateOnlineChatSlider;      // Slider_chat
extern const magma::Id CreateOnlineGroupButton;     // B_Player
extern const magma::Id CreateOnlineGroupList;       // Lst_players
extern const magma::Id CreateOnlinePlayerList;      // Lst_ListItem
extern const magma::Id CreateOnlineCatchAllButton;  // B_EmptyCatchAllButton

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

private:
    // Lists the players of the lobby or the friends, whichever the player chose.
    void ShowGroup(bool bLobby);
    void EnableChat(bool bEnable);                  // 0x250750
    void AddChatText(const TCHAR *Text);
    void ListenToFriends(bool bListen);

    // What the online service calls. Context is the page.
    static void AddPlayer(void *Context, const ANSICHAR *Name, INT InLobby);
    static void RemovePlayer(void *Context, const ANSICHAR *Name, INT InLobby);
    static void SetFriendState(void *Context, const ANSICHAR *Name, INT State);
    static void ReceiveChat(void *Context, const ANSICHAR *Name, const ANSICHAR *Text);

    enum {
        MESSAGE_CreateFailed = 0,
        MESSAGE_Failed = 51,
        MESSAGE_ServiceLost = 106
    };

    TArray<FString> FriendMenuTexts;                // 0x08
    TArray<FString> PlayerMenuTexts;                // 0x14
    CPlayerMenu PlayerMenu;                         // 0x20
    CFriendMenu FriendMenu;                         // 0x2c

public:
    CMenuPage *RoomPage;                            // 0x38, appears when the match is made

private:
    CMatchOptionList *OptionList;                   // 0x3c
    FMatchSettings Settings;                        // 0x40
    INT Match;                                      // 0x90c
    INT Delay;                                      // 0x910, the frames until the program makes the match
    CEditText *ChatInput;                           // 0x914
    magma::Widget *ChatWidget;                      // 0x918
    magma::Widget *SendButton;                      // 0x91c
    magma::Text *ChatText;                          // 0x920
    magma::Child *ChatSliderWidget;                 // 0x924
    magma::Slider *ChatSlider;                      // 0x928
    magma::Child *CatchAll;                         // 0x92c, behind the open list of groups
    magma::ButtonInst *GroupButton;                 // 0x930
    magma::Child *GroupWidget;                      // 0x934
    magma::List *GroupList;                         // 0x938, the lobby and the friends
    magma::List *PlayerList;                        // 0x93c
    INT Lobby;                                      // 0x940
    bool bChatEnabled;                              // 0x944
    bool bListens;                                  // 0x945, to the messages of the friends
    CChatNameStyle NameStyle;                       // 0x948
};

#endif // CAMPAIGN_MENUS_MATCH_CREATION_PAGE_H
