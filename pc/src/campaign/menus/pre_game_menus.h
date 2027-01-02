// pre_game_menus.h -- the menus before a game
//
// The names are invented, except that of the manager, which is the tag of its memory.
#ifndef CAMPAIGN_MENUS_PRE_GAME_MENUS_H
#define CAMPAIGN_MENUS_PRE_GAME_MENUS_H

#include "in_game_menus.h"

class CCDKeyPage;
class CGameTypePage;
class CManageGamePage;
class CProfilesPage;

// The messages between friends: 0x74 bytes.
// VIEW: class CFriendMessages, to be joined with friend_messages_page.h
class CFriendMessagesView {
public:
    CFriendMessagesView(CMenuManager *InManager);   // 0x23b0f0
    virtual ~CFriendMessagesView();

    bool Open();                                    // 0x23b6e0
    bool Close();                                   // 0x23b180

    BYTE unk_4[0x74 - 4];
};

// 0x17c bytes. Vtables at VA 0x110df7a0 and 0x110df790.
class CPreGameMenusManagerPC : public CMenuManagerParts, public CMessageListener {
public:
    CPreGameMenusManagerPC(USCMagmaInteraction *InInteraction, INT InPlayer);
    virtual ~CPreGameMenusManagerPC();
    virtual bool Initialize();
    virtual void VirtualSlot8();
    virtual void ShowSettings(bool bShow);
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void OnMessageAccepted(INT Message);

    bool Shutdown();                                // slot 2
    bool OnEvent(INT Event, INT Option, const TCHAR *Name);         // slot 7

    void ShowUnk150(bool bShow);                    // 0x226b90
    void StartSession(bool bClient, INT bReady, INT unk_3);         // 0x227520

    CPlayerProfile *GetProfile() { return Profile; }
    INT &GetSong() { return *(INT *)(unk_d0 + 0x1c); }                                  // 0xec, a guess

    magma::Package *MainPackage;                    // 0x14c
    magma::Page *unk_150;
    CGameTypePage *GameTypePage;                    // 0x154
    COptionsMenu *Options;                          // 0x158
    CFriendMessagesView *FriendMessages;                // 0x15c
    CCDKeyPage *CDKeyPage;                          // 0x160
    CManageGamePage *ManageGamePage;                // 0x164
    CProfilesPage *ProfilesPage;                    // 0x168
    FString LoadedName;                             // 0x16c
    bool bOpened;                                   // 0x178
};

#endif // CAMPAIGN_MENUS_PRE_GAME_MENUS_H
