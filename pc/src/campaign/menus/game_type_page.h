// game_type_page.h -- the first page: alone, cooperative or against others
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_GAME_TYPE_PAGE_H
#define CAMPAIGN_MENUS_GAME_TYPE_PAGE_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id GameTypePage;        // P_MenuGameType
extern const magma::Id GameTypeMenu;        // Lst_menu
extern const magma::Id VersionText;         // L_Version
extern UBOOL GStartsVersus;                 // 0x112327f0, name invented
extern const TCHAR *GVersionText;           // 0x111c2370, L"1.05.157", name invented

class CMoviesPage;
class COnlinePage;
class CSoloPage;

#pragma pack(push, 4)

// P_MenuGameType: 0x64 bytes. Vtables at VA 0x110e3fb8, 0x110e3fa0 and 0x110e3f94.
class CGameTypePage : public CMenuPage {
public:
    CGameTypePage(CMenuManager *InManager);
    virtual ~CGameTypePage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    enum { SinglePlayer, Cooperative, Adversarial, Credits, ExitGame };
    enum { MESSAGE_DamagedProfile = 76, MESSAGE_StartAdversarial = 101, MESSAGE_DamagedDefaultProfile = 102 };

    bool LoadLastProfile();

    CMenuPage *Chosen;
    CSoloPage *SoloPage;
    COnlinePage *OnlinePage;
    CMoviesPage *MoviesPage;
    magma::List *Menu;
    bool bStarted;
    bool bSoundPaused;
    FString DamagedProfile;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_GAME_TYPE_PAGE_H
