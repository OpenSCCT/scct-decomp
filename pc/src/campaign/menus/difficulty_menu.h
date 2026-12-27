// difficulty_menu.h -- the page that asks for the difficulty before a game starts
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_DIFFICULTY_MENU_H
#define CAMPAIGN_MENUS_DIFFICULTY_MENU_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id DifficultyPage;      // P_Difficulty
extern const magma::Id DifficultyList;      // Lst_Difficulty
extern const magma::Id SelectButton;        // B_Select

#pragma pack(push, 4)

// P_Difficulty: 0x50 bytes. Vtables at VA 0x110e39c0, 0x110e39a4 and 0x110e3998.
class CDifficultyPage : public CMenuPage {
public:
    CDifficultyPage(CMenuManager *InManager);
    virtual ~CDifficultyPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

    // What starts with the chosen difficulty: a new game, or one map of the profile.
    void PrepareNewGame();
    void PrepareMap(INT InMapIndex);

private:
    enum { StartsNewGame = 1, StartsMap };
    enum { MESSAGE_StartFailed = 601 };

    void StartGame(INT Difficulty);

    magma::List *Difficulties;
    INT Mode;
    INT MapIndex;
    bool bPrepared;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_DIFFICULTY_MENU_H
