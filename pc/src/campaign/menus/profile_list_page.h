// profile_list_page.h -- the page with the list of the profiles
//
// The names are invented, except those of the page and its widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_PROFILE_LIST_PAGE_H
#define CAMPAIGN_MENUS_PROFILE_LIST_PAGE_H

#include "page.h"
#include "profile_creation_page.h"

// P_Profiles: 0x54 bytes. Vtables at VA 0x110e4f00, 0x110e4ee8 and 0x110e4edc.
class CProfilesPage : public CMenuPage {
public:
    CProfilesPage(CMenuManager *InManager);
    virtual ~CProfilesPage();                           // 0x25d7d0
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);       // 0x25d830
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    enum {
        MESSAGE_DeleteProfile = 75,
        MESSAGE_DamagedProfile = 76,
        MESSAGE_CreateProfile = 77,
        MESSAGE_LastProfile = 201,
        MESSAGE_DefaultProfile = 202,
        MESSAGE_DeleteFailed = 203
    };

    void ListProfiles();
    bool UseSelectedProfile();
    bool DeleteSelectedProfile(bool bConfirmed);

    bool bFilled;                                       // 0x40
    bool unk_41;
    magma::List *Profiles;                              // 0x44
    INT unk_48;
    INT unk_4c;
    CCreateProfilePage *CreatePage;                     // 0x50
};

#endif // CAMPAIGN_MENUS_PROFILE_LIST_PAGE_H
