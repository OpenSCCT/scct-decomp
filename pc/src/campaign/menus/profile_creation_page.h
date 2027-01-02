// profile_creation_page.h -- the page on which the player names a new profile
//
// The names are invented, except those of the page and its widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_PROFILE_CREATION_PAGE_H
#define CAMPAIGN_MENUS_PROFILE_CREATION_PAGE_H

#include "page.h"
#include "../magma/edit_box.h"

// P_CreateProfile: 0x44 bytes. Vtables at VA 0x110e4b38, 0x110e4b1c and 0x110e4b10.
class CCreateProfilePage : public CMenuPage {
public:
    CCreateProfilePage(CMenuManager *InManager);
    virtual ~CCreateProfilePage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);       // 0x25b9f0
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();                               // 0x25b9d0
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    enum { MESSAGE_DamagedProfile = 76, MESSAGE_ProfileExists = 77 };

    UBOOL GetTypedName(FString &Name);
    void CreateProfile();
    void DeleteProfile();

    magma::EditBox *NameBox;                            // 0x40
};

#endif // CAMPAIGN_MENUS_PROFILE_CREATION_PAGE_H
