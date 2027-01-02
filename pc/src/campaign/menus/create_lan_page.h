// create_lan_page.h -- the page on which the player creates a match in the local network
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_CREATE_LAN_PAGE_H
#define CAMPAIGN_MENUS_CREATE_LAN_PAGE_H

#include "match_option_list.h"
#include "page.h"
#include "room_lan_page.h"
#include "session_listener.h"

// The names of the page and its button, as numbers.
extern const magma::Id CreateLanPage;               // P_MenuRoomCreateLan
extern const magma::Id CreateLanButton;             // B_LoadGame

// P_MenuRoomCreateLan: 0x918 bytes. Vtables at VA 0x110e3060, 0x110e3048, 0x110e303c and 0x110e3028.
class CCreateLanPage : public CMenuPage, public CSessionListener {
public:
    CCreateLanPage(CMenuManager *InManager);
    virtual ~CCreateLanPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    UBOOL StartNetwork();
    bool CreateMatch();

    FMatchSettings Settings;                        // 0x44
    CRoomLanPage *RoomPage;                         // 0x910
    CMatchOptionList *OptionList;                   // 0x914
};

#endif // CAMPAIGN_MENUS_CREATE_LAN_PAGE_H
