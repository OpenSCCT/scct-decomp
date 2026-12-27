// solo_page.h -- the menu of the single player game
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_SOLO_PAGE_H
#define CAMPAIGN_MENUS_SOLO_PAGE_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id SoloPage;            // P_MenuSolo
extern const magma::Id SoloMenu;            // Lst_menu
extern const magma::Id ProfileNameText;     // L_ProfileValue

class CDifficultyPage;
class CExtrasMenu;
class CLoadGamePage;
class CTrainingPage;

#pragma pack(push, 4)

// P_MenuSolo: 0x58 bytes. Vtables at VA 0x110e4208, 0x110e41ec and 0x110e41e0.
class CSoloPage : public CMenuPage {
public:
    CSoloPage(CMenuManager *InManager);
    virtual ~CSoloPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    enum { Continue, LoadGame, NewGame, Training, Settings, Profiles, Extras };

    void ContinueGame();
    void UpdateContinue();

    magma::Text *ProfileText;
    magma::List *Menu;
    CLoadGamePage *LoadGamePage;
    CDifficultyPage *DifficultyPage;
    CTrainingPage *TrainingPage;
    CExtrasMenu *ExtrasPage;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_SOLO_PAGE_H
