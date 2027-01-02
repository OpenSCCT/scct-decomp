// room_online_page.h -- the page on which the players of an online match wait for its start
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_ROOM_ONLINE_PAGE_H
#define CAMPAIGN_MENUS_ROOM_ONLINE_PAGE_H

#include "chat_page.h"
#include "connected_page.h"
#include "match_calls.h"
#include "session_listener.h"
#include "../magma/instances.h"
#include "../magma/list_content.h"
#include "../magma/text.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id RoomOnlinePage;              // P_RoomOnline
extern const magma::Id RoomOnlinePlayers;           // Lst_Players
extern const magma::Id RoomOnlineVoiceColumn;       // I_sound
extern const magma::Id RoomOnlineReadyColumn;       // I_ready
extern const magma::Id RoomOnlineNameColumn;        // L_PlayerName
extern const magma::Id RoomOnlineReadyIcon;         // lobby_icon_ready
extern const magma::Id RoomOnlineVoiceIcon;         // lobby_icon_sound
extern const magma::Id RoomOnlineMatchName;         // L_SessionName_Val
extern const magma::Id RoomOnlineMap;               // L_SessionMap_Val
extern const magma::Id RoomOnlineDifficulty;        // L_SessionDifficulty_Val
extern const magma::Id RoomOnlineBriefing;          // L_Briefing
extern const magma::Id RoomOnlineReadyButton;       // B_ReadyLaunch
extern const magma::Id RoomOnlineManageButton;      // B_Manage
extern const magma::Id RoomOnlineKickButton;        // B_Kick

// P_RoomOnline: 0xb8 bytes, the base class CMenuPage from 0x78 on. Vtables at VA 0x110e1c30, 0x110e1c1c, 0x110e1bd0,
// 0x110e1bb4 and 0x110e1ba8.
class CRoomOnlinePage : public CChatPage, public CConnectedPage, public CSessionListener {
public:
    CRoomOnlinePage(CMenuManager *InManager);
    virtual ~CRoomOnlinePage();
    virtual void OnSessionEnded();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    bool LaunchMatch();
    bool LaunchAsHost();
    bool LaunchAsClient();
    void UpdatePlayers(FLOAT Seconds);
    void UpdateSettings(FLOAT Seconds);
    void CheckPlayers(FLOAT Seconds);
    void ShowHostButtons(bool bShow)
    {
        bHostButtons = bShow;
        ManageButton->SetVisible(bShow);
        KickButton->SetVisible(bShow);
    }

    static void PlayerAdded(void *Context, const ANSICHAR *Name, INT InMatch, INT InLobby);
    static void PlayerRemoved(void *Context, const ANSICHAR *Name, INT InMatch, INT InLobby);
    static void MatchFound(void *Context, INT InMatch, INT InLobby, const ANSICHAR *Name, INT InPlayerCount,
                           const FFoundSettings *Found, const ANSICHAR *Version);

    enum {
        MESSAGE_ServiceFailed = 30,
        MESSAGE_Quit = 56,
        MESSAGE_CannotLaunch = 67,
        MESSAGE_LaunchFailed = 68,
        MESSAGE_Kick = 108,
        MESSAGE_Kicked = 109
    };

    magma::List *PlayerList;                        // 0x30
    magma::Material *ReadyIcon;                     // 0x34
    magma::Material *VoiceIcon;                     // 0x38
    magma::Text *NameText;                          // 0x3c
    magma::Text *MapText;                           // 0x40
    magma::Text *DifficultyText;                    // 0x44
    magma::Text *BriefingText;                      // 0x48
    magma::ButtonInst *ReadyButton;                 // 0x4c
    magma::Child *KickButton;                       // 0x50
    magma::Child *ManageButton;                     // 0x54
    INT Match;                                      // 0x58
    INT Lobby;                                      // 0x5c
    INT PlayerCount;                                // 0x60, as the online service knows it
    FLOAT CheckTime;                                // 0x64, since the last look at each of the three
    FLOAT PlayersTime;                              // 0x68
    FLOAT SettingsTime;                             // 0x6c
    bool bCounting;                                 // 0x70, nothing sets it
    bool bHostButtons;                              // 0x71
    bool bLaunchFailed;                             // 0x72
    bool bWasHost;                                  // 0x73
};

#endif // CAMPAIGN_MENUS_ROOM_ONLINE_PAGE_H
