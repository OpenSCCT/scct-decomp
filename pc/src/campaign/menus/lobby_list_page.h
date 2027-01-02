// lobby_list_page.h -- the page with the lobbies of the online service and its news
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_LOBBY_LIST_PAGE_H
#define CAMPAIGN_MENUS_LOBBY_LIST_PAGE_H

#include "online_menu_page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id LobbyListPage;               // P_MenuLobbyList
extern const magma::Id LobbyListJoinButton;         // B_Join
extern const magma::Id LobbyListLobbies;            // Lst_Lobby
extern const magma::Id LobbyListNews;               // L_MOTD
extern const magma::Id LobbyListNameColumn;         // L_OptionName
extern const magma::Id LobbyListCountColumn;        // L_OptionValue
extern const magma::Id LobbyListNewsSlider;         // Slider_MOTD
extern const magma::Id LobbyListChatText;           // L_Chat
extern const magma::Id LobbyListChatArea;           // A_ChatDisplay

enum { NEWS_Length = 512 };

// The online service calls these for each lobby and when it has news.
typedef void (*LobbyFoundFunction)(void *Context, INT Lobby, const ANSICHAR *Name, INT PlayerCount);
typedef void (*NewsFunction)(void *Context, const ANSICHAR *ServiceNews, const ANSICHAR *GameNews);

bool GetGameNews(ANSICHAR *Text);                                           // 0x1a4050
bool GetServiceNews(ANSICHAR *Text);                                        // 0x1a4080
void SetNewsFunction(void *Context, NewsFunction Function);                 // 0x1a40b0
bool HasLobbyAnswered();                                                    // 0x1a4210
bool JoinLobby(INT Lobby);                                                  // 0x1a4380
bool AskForMatches();                                                       // 0x1a43f0
void SetLobbyFoundFunction(void *Context, LobbyFoundFunction Function);     // 0x1a4430
bool NeedsCdKey();                                                          // 0x1a4860

// VIEW: the page that asks for the CD key, to be joined with its own header
class CCdKeyPage : public CConnectedPage {
public:
    BYTE unk_8[0x34 - 0x8];
    bool bCanceled;                                 // 0x34
};

// VIEW: part of CPreGameMenuManager, to be joined with menu_manager.h
class CMenuManagerCdKey : public CPreGameMenuManager {
public:
    BYTE unk_member[0x160 - sizeof(CPreGameMenuManager)];
    CCdKeyPage *CdKeyPage;                          // 0x160
};

// 0x78 bytes, the base class CMenuPage from 0x38 on. Vtables at VA 0x110e2a40, 0x110e2a24 and 0x110e2a18.
class CLobbyListPage : public CConnectedPage {
public:
    CLobbyListPage(CMenuManager *InManager);
    virtual ~CLobbyListPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    enum { MESSAGE_Failed = 9, MESSAGE_LogOff = 61 };

    static void LobbyFound(void *Context, INT Lobby, const ANSICHAR *Name, INT PlayerCount);
    static void ShowNews(void *Context, const ANSICHAR *ServiceNews, const ANSICHAR *GameNews);

    // The lobby with the fewest players, for a game that the player hosts at once.
    struct FQuietLobby {
        INT Lobby;
        INT Line;
        INT PlayerCount;
    };

    COnlineMenuPage *OnlineMenu;                    // 0x08
    magma::List *Lobbies;                           // 0x0c
    magma::Text *NewsText;                          // 0x10
    magma::Widget *JoinButton;                      // 0x14
    bool bJoining;                                  // 0x18
    FQuietLobby Quiet;                              // 0x1c
    magma::Child *NewsSliderWidget;                 // 0x28
    magma::Slider *NewsSlider;                      // 0x2c
    magma::Text *ChatText;                          // 0x30
};

#endif // CAMPAIGN_MENUS_LOBBY_LIST_PAGE_H
