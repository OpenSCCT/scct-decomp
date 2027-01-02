// connected_page.h -- what the pages that need the online service have in common
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_CONNECTED_PAGE_H
#define CAMPAIGN_MENUS_CONNECTED_PAGE_H

#include "page.h"

// The friends of the player, of whom the online service tells. Found at 0x15c of the menu manager.
// VIEW: class of friends_messages.cpp, to be joined with its own header
class CFriendMessages {
public:
    void Clear();                                               // 0x23ad70
    void Listen(bool bListen);                                  // 0x23c5c0
};

// VIEW: part of CPreGameMenuManager, to be joined with menu_manager.h
class CMenuManagerFriends : public CMenuManager {
public:
    CFriendMessages *GetFriendMessages();                       // 0x226c40
};

// A page that closes as soon as the online service is lost. CMenuPage is a virtual base class, since a page can have
// the abilities of several such classes. Vtables at VA 0x110e32f8, 0x110e32dc and 0x110e32d0.
class CConnectedPage : public virtual CMenuPage {
public:
    CConnectedPage(CMenuManager *InManager);
    virtual ~CConnectedPage();
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual void OnMessageAccepted(INT Message);

protected:
    bool bServiceSeen;                              // 0x04, the service was active while the page was shown
};

#endif // CAMPAIGN_MENUS_CONNECTED_PAGE_H
