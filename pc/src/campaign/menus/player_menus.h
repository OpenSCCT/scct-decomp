// player_menus.h -- the menus of the players, friends and ignored players that the online pages list
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_PLAYER_MENUS_H
#define CAMPAIGN_MENUS_PLAYER_MENUS_H

#include "connected_page.h"
#include "context_menu.h"

// How a friend is connected. A list of friends keeps it as the number of the line.
enum EFriendState {
    FRIEND_Offline,
    FRIEND_Online,
    FRIEND_Playing
};

// The online service calls these for each player of a list. Context is what the page registered.
typedef void (*PlayerFunction)(void *Context, const ANSICHAR *Name);
typedef void (*GroupPlayerFunction)(void *Context, const ANSICHAR *Name, INT Group);
typedef void (*FriendFunction)(void *Context, const ANSICHAR *Name, INT State);

void SetPlayerAddedFunction(void *Context, PlayerFunction Function);        // 0x1a44b0
void SetPlayerAddedFunction(void *Context, GroupPlayerFunction Function);   // 0x1a44b0
void SetPlayerRemovedFunction(void *Context, PlayerFunction Function);      // 0x1a44d0
void SetPlayerRemovedFunction(void *Context, GroupPlayerFunction Function); // 0x1a44d0
void SetIgnoredPlayerFunction(void *Context, PlayerFunction Function);      // 0x1a4780
bool RequestPlayers();                                                      // 0x1a4410
bool RequestIgnoredPlayers();                                               // 0x1a4660
bool AddFriend(const ANSICHAR *Name);                                       // 0x1a4680
bool IgnorePlayer(const ANSICHAR *Name);                                    // 0x1a46a0
bool StopIgnoringPlayer(const ANSICHAR *Name);                              // 0x1a46e0

// VIEW: part of CFriendMessages, to be joined with connected_page.h
class CFriendList : public CFriendMessages {
public:
    INT FindFriend(const TCHAR *Name);                                      // 0x23a7a0
    bool IsFriend(const TCHAR *Name);                                       // 0x23a920
    bool HasFriend(const TCHAR *Name) { return FindFriend(Name) >= 0; }
    bool RemoveFriend(const TCHAR *Name);                                   // 0x23af30
    void SetFriendFunction(void *Context, FriendFunction Function);         // 0x23b430
};

// VIEW: part of CPreGameMenuManager, to be joined with menu_manager.h
class CMenuManagerPlayers : public CMenuManager {
public:
    CFriendList *GetFriends();                                              // 0x226c40
    void OpenMenu(const TArray<FString> &Texts, CContextMenuListener *Listener, const TArray<FLOAT> *TimeOffsets,
                  DWORD EnabledLines);                                      // 0x1d4640
};

// Adds a line to one of the menus.
inline void AddMenuText(TArray<FString> &Texts, const FString &Text)
{
    Texts(Texts.AddZeroed()) = Text;
}

// The menu of a player who takes part. Vtable at VA 0x110e16c0.
class CPlayerMenu : public CContextMenuListener {
public:
    enum { MENU_AddFriend, MENU_Ignore };
    enum { LINES_All = 3, LINES_Ignore = 2 };

    CPlayerMenu() : List(0) {}
    virtual void OnLineChosen(INT Line, INT Number, const FString &Text);
    virtual void OnMenuCanceled(INT Line, INT Number, const FString &Text);

    magma::List *List;                              // 0x04
    CMenuManager *Manager;                          // 0x08
};

// The menu of a friend. Vtable at VA 0x110e160c.
class CFriendMenu : public CContextMenuListener {
public:
    enum { LINES_All = 7, LINES_NoMessage = 3 };

    CFriendMenu() : List(0) {}
    virtual void OnLineChosen(INT Line, INT Number, const FString &Text);
    virtual void OnMenuCanceled(INT Line, INT Number, const FString &Text);

    magma::List *List;                              // 0x04
    CMenuManager *Manager;                          // 0x08
};

// The menu of an ignored player. Vtable at VA 0x110e1614.
class CIgnoredPlayerMenu : public CContextMenuListener {
public:
    CIgnoredPlayerMenu() : List(0) {}
    virtual void OnLineChosen(INT Line, INT Number, const FString &Text);
    virtual void OnMenuCanceled(INT Line, INT Number, const FString &Text);

    magma::List *List;                              // 0x04
    CMenuManager *Manager;                          // 0x08
};

#endif // CAMPAIGN_MENUS_PLAYER_MENUS_H
