// load_level_menu.h -- the page for playing a map again that the player has reached
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_LOAD_LEVEL_MENU_H
#define CAMPAIGN_MENUS_LOAD_LEVEL_MENU_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id LoadLevelPage;       // P_MenuLoadLevel
extern const magma::Id MapListWidget;       // Lst_Maps
extern const magma::Id LoadButton;          // B_Load
extern const magma::Id MapArea;             // A_map
extern const magma::Id MapImage;            // I_Maps
extern const magma::Id InfoArea;            // AInst_SaveInfo
extern const magma::Id RatingText;          // L_RatingValue
extern const magma::Id TimePlayedText;      // L_TimePlayedValue

class CDifficultyPage;

#pragma pack(push, 4)

// P_MenuLoadLevel: 0x58 bytes. Vtables at VA 0x110e3e30, 0x110e3e14 and 0x110e3e08.
class CLoadLevelPage : public CMenuPage {
public:
    CLoadLevelPage(CMenuManager *InManager);
    virtual ~CLoadLevelPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    void ShowMapImage(INT MapId);
    void ListMaps();
    void ChooseDifficulty();
    void ClearInfo();
    void UpdateInfo();

    CDifficultyPage *DifficultyPage;
    magma::List *Maps;
    magma::Image *Map;
    magma::Area *Info;
    magma::Text *Rating;
    magma::Text *TimePlayed;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_LOAD_LEVEL_MENU_H
