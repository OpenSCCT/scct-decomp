// load_game_menu.h -- the page for loading a saved game
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_LOAD_GAME_MENU_H
#define CAMPAIGN_MENUS_LOAD_GAME_MENU_H

#include "save_list_menu.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id LoadGamePage;        // P_MenuLoadGame
extern const magma::Id LoadGameList;            // Lst_Saves
extern const magma::Id LoadGameButton;          // B_Load

class CLoadLevelPage;

#pragma pack(push, 4)

// P_MenuLoadGame: 0x74 bytes. Vtables at VA 0x110e3f28, 0x110e3f0c and 0x110e3f00.
class CLoadGamePage : public CSaveListPage {
public:
    CLoadGamePage(CMenuManager *InManager);
    virtual ~CLoadGamePage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool Open(magma::Package *InPackage);
    virtual void SetTexts();

private:
    CLoadLevelPage *LevelPage;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_LOAD_GAME_MENU_H
