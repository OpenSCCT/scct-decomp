// lobby_page.h -- the page with the matches, the players and the chat of a lobby
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_LOBBY_PAGE_H
#define CAMPAIGN_MENUS_LOBBY_PAGE_H

#include "lobby_page_views.h"
#include "match_calls.h"
#include "match_creation_page.h"
#include "match_filter_page.h"
#include "room_online_page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id LobbyPage;                   // P_LobbyOnline
extern const magma::Id LobbyMatchList;              // Lst_Server
extern const magma::Id LobbyPlayerList;             // Lst_ListItem
extern const magma::Id LobbyCatchAllButton;         // B_EmptyCatchAllButton
extern const magma::Id LobbyGroupButton;            // B_Player
extern const magma::Id LobbyGroupList;              // Lst_players
extern const magma::Id LobbyNameColumn;             // L_Name
extern const magma::Id LobbyModeColumn;             // L_GameMode
extern const magma::Id LobbyMapColumn;              // L_Map
extern const magma::Id LobbyPingColumn;             // I_ping
extern const magma::Id LobbyCreateButton;           // B_Create
extern const magma::Id LobbyJoinButton;             // B_Join
extern const magma::Id LobbyRefreshButton;          // B_Refresh
extern const magma::Id LobbyBackwardButton;         // B_Backward
extern const magma::Id LobbyForwardButton;          // B_Foward
extern const magma::Id LobbyPageIndex;              // L_PageIndex
extern const magma::Id LobbyCancelSearchButton;     // B_CancelSearch
extern const magma::Id LobbySearchArea;             // A_Searching
extern const magma::Id LobbySendButton;             // B_Send
extern const magma::Id LobbyChatBox;                // L_Chat
extern const magma::Id LobbyChatArea;               // A_ChatDisplay
extern const magma::Id LobbyChatSlider;             // Slider_chat
extern const magma::Id LobbyFilterButton;           // B_Filter
extern const magma::Id LobbyGoodPing;               // ping_good
extern const magma::Id LobbyMediumPing;             // ping_medium
extern const magma::Id LobbyBadPing;                // ping_bad
extern const magma::Id LobbyKeyIcon;                // icon_key
extern const magma::Id LobbyKeyColumn;              // I_Key

extern bool GUseSessionSwitches;                    // 0x111c231e
extern FString GLobbyChatUnavailableText;           // 0x1122dba8
extern FString GSearchText;                         // 0x1122dbb4
extern FString GSearchCancelText;                   // 0x1122dbc0

// One line of the list of matches.
struct FFoundMatch {
    enum { STATE_Open, STATE_Full, STATE_OtherVersion = 4, STATE_Failed };

    FFoundMatch() : Name(L"") {}

    FString Name;                                   // 0x00
    INT Mode;                                       // 0x0c
    INT MapId;                                      // 0x10
    INT Ping;                                       // 0x14
    INT Match;                                      // 0x18, the number that the online service gave it
    INT State;                                      // 0x1c
    bool bPassword;                                 // 0x20
};

// 0x120 bytes, the base class CMenuPage from 0xe0 on. Vtables at VA 0x110e29c4, 0x110e2978, 0x110e2960 and 0x110e2954.
class CLobbyPage : public CConnectedPage, public CSessionListener {
public:
    CLobbyPage(CMenuManager *InManager);
    virtual ~CLobbyPage();
    virtual void OnSessionEvent(INT Event);
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseDblClick(magma::Widget &Widget, const magma::MouseEvent &Event);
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
    // The matches, lobby_matches.cpp.
    void CreateMatch();
    void JoinSelected();
    bool JoinMatch(FMatchSettings Settings);
    bool JoinFoundMatch();
    void StopSearch();
    void ShowMatches(INT First);
    void UpdatePageText();
    static void MatchFound(void *Context, INT InMatch, INT InLobby, const ANSICHAR *Name, INT PlayerCount,
                           const FFoundSettings *Found, const ANSICHAR *Version);
    static void MatchRemoved(void *Context, INT InMatch);

    // The players and the chat, lobby_players.cpp.
    void ListenToFriends(bool bListen);
    void ShowGroup(bool bLobby);
    void EnableChat(bool bEnable);                  // 0x248c10
    void AddChatText(const TCHAR *Message);
    static void AddPlayer(void *Context, const ANSICHAR *Name, INT InLobby);
    static void RemovePlayer(void *Context, const ANSICHAR *Name, INT InLobby);
    static void SetFriendState(void *Context, const ANSICHAR *Name, INT State);
    static void ReceiveChat(void *Context, const ANSICHAR *Name, const ANSICHAR *Text);

    enum { MATCHES_PerPage = 25 };
    enum { MESSAGE_Failed = 104, MESSAGE_ServiceLost = 106 };
    enum { SEARCH_None, SEARCH_Wanted, SEARCH_Running };

    magma::List *MatchList;                         // 0x0c
    magma::Child *CatchAll;                         // 0x10, behind the open list of groups
    magma::ButtonInst *GroupButton;                 // 0x14
    magma::Widget *RefreshButton;                   // 0x18
    magma::Child *GroupWidget;                      // 0x1c
    magma::List *GroupList;                         // 0x20, the lobby and the friends
    magma::List *PlayerList;                        // 0x24
    magma::Text *PageText;                          // 0x28
    magma::Child *CancelSearchButton;               // 0x2c
    magma::Child *SearchArea;                       // 0x30
    CEditText *ChatInput;                           // 0x34
    magma::Widget *ChatWidget;                      // 0x38
    magma::Widget *SendButton;                      // 0x3c
    magma::Text *ChatText;                          // 0x40
    magma::Child *ChatSliderWidget;                 // 0x44
    magma::Slider *ChatSlider;                      // 0x48
    CMatchCreationPage *CreationPage;               // 0x4c
    CConnectedPage *RoomPage;                       // 0x50

public:
    CMatchFilterPage *FilterPage;                   // 0x54

private:
    INT Match;                                      // 0x58, the one that the player joins
    INT Lobby;                                      // 0x5c
    INT MatchLobby;                                 // 0x60, the lobby as its matches name it
    FLOAT SearchDelay;                              // 0x64, until the matches are asked for
    FLOAT RefreshDelay;                             // 0x68, until the player can ask again
    TArray<FFoundMatch *> Matches;                  // 0x6c
    TArray<FString> FriendMenuTexts;                // 0x78
    TArray<FString> PlayerMenuTexts;                // 0x84
    CPlayerMenu PlayerMenu;                         // 0x90
    CFriendMenu FriendMenu;                         // 0x9c
    INT FirstMatch;                                 // 0xa8, the one in the first line of the list
    bool bEndsSearch;                               // 0xac, the search ends with the page
    bool bChatEnabled;                              // 0xad
    bool bListens;                                  // 0xae
    bool bShowsSearch;                              // 0xaf, the button shows that a search runs
    bool unk_b0;

public:
    bool bCreatesMatch;                             // 0xb1, the page to make a match comes at once

private:
    bool bProgressShown;                            // 0xb2
    INT Search;                                     // 0xb4, what the search was before the player joined a match
    FLOAT BlinkTime;                                // 0xb8
    CChatNameStyle NameStyle;                       // 0xbc
    magma::Material *GoodPing;                      // 0xc0
    magma::Material *MediumPing;                    // 0xc4
    magma::Material *BadPing;                       // 0xc8
    magma::Material *KeyIcon;                       // 0xcc
    CServerPasswordPage *PasswordPage;              // 0xd0
    bool bTriesAgain;                               // 0xd4, this time through the addresses of the host
    bool bFailed;                                   // 0xd5
    bool bAsksPassword;                             // 0xd6
    INT PasswordMatch;                              // 0xd8, the one whose password the player types
};

#endif // CAMPAIGN_MENUS_LOBBY_PAGE_H
