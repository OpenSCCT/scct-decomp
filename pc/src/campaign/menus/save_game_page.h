// save_game_page.h -- the page for saving the running game
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_SAVE_GAME_PAGE_H
#define CAMPAIGN_MENUS_SAVE_GAME_PAGE_H

#include "save_list_menu.h"
#include "../magma/edit_box.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id SaveGamePage;        // P_MenuSaveGame
extern const magma::Id SaveGameList;            // Lst_Saves
extern const magma::Id NameEditBox;         // E_SaveName

#pragma pack(push, 4)

// P_MenuSaveGame: 0x80 bytes. Vtables at VA 0x110e3af8, 0x110e3adc and 0x110e3ad0.
class CSaveGamePage : public CSaveListPage {
public:
    CSaveGamePage(CMenuManager *InManager);
    virtual ~CSaveGamePage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();
    virtual void UpdateInfo();

private:
    enum { MESSAGE_NoName = 83, MESSAGE_Overwrite = 84 };

    void SaveGame(const FString &Name);
    // The line of a saved game, or -1.
    INT FindSave(FString Name);
    // The name in the box, without the blanks at its end.
    UBOOL GetTypedName(FString &Name);

    magma::EditBox *NameBox;
    FString NewName;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_SAVE_GAME_PAGE_H
