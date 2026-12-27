// save_list_menu.h -- what the pages for saving and for loading a game have in common
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_SAVE_LIST_MENU_H
#define CAMPAIGN_MENUS_SAVE_LIST_MENU_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id SaveListWidget;            // Lst_Saves
extern const magma::Id NameColumnText;      // L_Text
extern const magma::Id DateColumnText;      // L_Date
extern const magma::Id CreateWidget;        // B_Create
extern const magma::Id DeleteWidget;        // B_Delete
extern const magma::Id MapText;             // L_MapValue
extern const magma::Id DifficultyText;      // L_DifficultyValue
extern const magma::Id SaveMapImage;            // I_Maps
extern const magma::Id SaveMapArea;             // A_map
extern const magma::Id SaveInfoArea;            // AInst_SaveInfo

#pragma pack(push, 4)

// 0x70 bytes. Vtables at VA 0x110e3d20, 0x110e3d08 and 0x110e3cfc.
class CSaveListPage : public CMenuPage {
public:
    CSaveListPage(CMenuManager *InManager, magma::Id InPageId);
    virtual ~CSaveListPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();
    // Shows the map and the difficulty of the selected game.
    virtual void UpdateInfo();

    INT GetSelectedLine();
    void LoadSelectedGame();

protected:
    enum { MESSAGE_DeleteGame = 80, MESSAGE_LoadGame = 87, MESSAGE_LoadFailed = 93 };

    void ListSaves();
    void DeleteSelectedGame();
    void ShowMapImage(INT MapId);
    void ClearInfo();

    magma::List *Saves;
    magma::Image *Map;
    magma::Text *MapName;
    magma::Text *Difficulty;
    magma::Widget *CreateButton;
    magma::Widget *DeleteButton;
    magma::Area *Info;
    magma::Id PageId;
    signed char NameColumn;
    signed char DateColumn;
    FString SaveName;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_SAVE_LIST_MENU_H
