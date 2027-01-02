// room_lan_page.h -- the page on which the players of a match in the local network wait for its start
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_ROOM_LAN_PAGE_H
#define CAMPAIGN_MENUS_ROOM_LAN_PAGE_H

#include "chat_page.h"
#include "../magma/instances.h"
#include "../magma/list_content.h"
#include "../magma/text.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id RoomLanPage;                 // P_LobbyLan
extern const magma::Id RoomLanPlayers;              // Lst_Players
extern const magma::Id RoomLanVoiceColumn;          // I_sound
extern const magma::Id RoomLanReadyColumn;          // I_ready
extern const magma::Id RoomLanNameColumn;           // L_PlayerName
extern const magma::Id RoomLanReadyIcon;            // lobby_icon_ready
extern const magma::Id RoomLanVoiceIcon;            // lobby_icon_sound
extern const magma::Id RoomLanMatchName;            // L_SessionName_Val
extern const magma::Id RoomLanMap;                  // L_SessionMap_Val
extern const magma::Id RoomLanDifficulty;           // L_SessionDifficulty_Val
extern const magma::Id RoomLanBriefing;             // L_Briefing
extern const magma::Id RoomLanReadyButton;          // B_ReadyLaunch
extern const magma::Id RoomLanManageButton;         // B_Manage

// P_LobbyLan: 0x98 bytes, the base class CMenuPage from 0x58 on. Vtables at VA 0x110e2d6c, 0x110e2d20, 0x110e2d04 and
// 0x110e2cf8.
class CRoomLanPage : public CChatPage {
public:
    CRoomLanPage(CMenuManager *InManager);
    virtual ~CRoomLanPage();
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
    bool LaunchMatch();
    bool LaunchAsHost();
    bool LaunchAsClient();
    void UpdatePlayers(FLOAT Seconds);
    void UpdateSettings(FLOAT Seconds);

    enum {
        MESSAGE_Quit = 56,
        MESSAGE_CannotLaunch = 67,
        MESSAGE_LaunchFailed = 68
    };

    magma::List *PlayerList;                        // 0x24
    magma::Material *ReadyIcon;                     // 0x28
    magma::Material *VoiceIcon;                     // 0x2c
    magma::Text *NameText;                          // 0x30
    magma::Text *MapText;                           // 0x34
    magma::Text *DifficultyText;                    // 0x38
    magma::Text *BriefingText;                      // 0x3c
    magma::ButtonInst *ReadyButton;                 // 0x40
    magma::Widget *ManageButton;                    // 0x44
    FLOAT PlayersTime;                              // 0x48, since the last look at the players and at the settings
    FLOAT SettingsTime;                             // 0x4c
    bool bLaunched;                                 // 0x50
    bool bHostButtons;                              // 0x51
    bool bLaunchFailed;                             // 0x52
    bool bDisconnected;                             // 0x53
};

#endif // CAMPAIGN_MENUS_ROOM_LAN_PAGE_H
