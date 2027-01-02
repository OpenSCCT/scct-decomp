// friends_page.h -- the page with the lists of players, friends and ignored players
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_FRIENDS_PAGE_H
#define CAMPAIGN_MENUS_FRIENDS_PAGE_H

#include "player_menus.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id FriendsPage;                 // P_FriendsManagement
extern const magma::Id StopIgnoringButton;          // B_RemoveFromBlack
extern const magma::Id IgnorePlayerButton;          // B_MoveToBlack
extern const magma::Id AddFriendButton;             // B_MoveToFriends
extern const magma::Id RemoveFriendButton;          // B_RemoveFromFriends
extern const magma::Id FriendsPagePlayerList;       // Lst_ListPlayers
extern const magma::Id FriendsPageIgnoredList;      // Lst_ListBlack
extern const magma::Id FriendsPageFriendList;       // Lst_ListFriends

// 0xb0 bytes, the base class CMenuPage from 0x70 on. Vtables at VA 0x110e1818, 0x110e17fc and 0x110e17f0.
class CFriendsPage : public CConnectedPage {
public:
    enum EPlayerList {
        LIST_Players,
        LIST_Friends,
        LIST_Ignored
    };

    CFriendsPage(CMenuManager *InManager);
    virtual ~CFriendsPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    // Enables the buttons for the players of one of the lists.
    void EnableButtons(INT PlayerList);

    // What the online service calls. Context is the page.
    static void AddPlayer(void *Context, const ANSICHAR *Name);
    static void RemovePlayer(void *Context, const ANSICHAR *Name);
    static void SetFriendState(void *Context, const ANSICHAR *Name, INT State);
    static void AddIgnoredPlayer(void *Context, const ANSICHAR *Name);

    magma::List *PlayerList;                        // 0x08
    magma::List *IgnoredList;                       // 0x0c
    magma::List *FriendList;                        // 0x10
    TArray<FString> FriendMenuTexts;                // 0x14
    TArray<FString> PlayerMenuTexts;                // 0x20
    TArray<FString> IgnoredMenuTexts;               // 0x2c
    CPlayerMenu PlayerMenu;                         // 0x38
    CFriendMenu FriendMenu;                         // 0x44
    CIgnoredPlayerMenu IgnoredMenu;                 // 0x50
    magma::Widget *IgnoreButton;                    // 0x5c
    magma::Widget *AddButton;                       // 0x60
    magma::Widget *RemoveButton;                    // 0x64
    magma::Widget *StopButton;                      // 0x68
};

#endif // CAMPAIGN_MENUS_FRIENDS_PAGE_H
