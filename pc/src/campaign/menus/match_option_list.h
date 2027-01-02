// match_option_list.h -- the list with the options of a match that is hosted or looked for
//
// The names are invented, except those of the widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_MATCH_OPTION_LIST_H
#define CAMPAIGN_MENUS_MATCH_OPTION_LIST_H

#include "option_list.h"
#include "option_values.h"
#include "../magma/instances.h"
#include "../magma/list_content.h"

// What the player chose: 0x80 bytes. Vtable at VA 0x110e30ac.
// VIEW: struct FSessionOptions, to be joined with option_values.h
class CMatchOptions {
public:
    CMatchOptions() { Reset(); }
    virtual ~CMatchOptions() {}

    void Reset();                                   // 0x251290

    TCHAR Name[20];                                 // 0x04
    TCHAR Password[16];                             // 0x2c
    INT bPrivate;                                   // 0x4c
    INT MapId;                                      // 0x50
    INT Difficulty;                                 // 0x54
    INT Mode;                                       // 0x58
    INT Language;                                   // 0x5c
    INT Voice;                                      // 0x60
    INT FriendlyFire;                               // 0x64
    INT unk_68;
    INT unk_6c[5];
};

// The option for the mode of the match, which tells the one for the map.
// VIEW: part of CSessionModeOption, to be joined with option_values.h
class CMatchModeOption : public COption {
public:
    void SetMapOption(CSessionMapOption *InMapOption) { MapOption = InMapOption; }

private:
    INT Mode;                                       // 0x0c
    CSessionMapOption *MapOption;                   // 0x10
};

// Fills the list Lst_RoomOptions with one line for each option. Vtable at VA 0x110e30b0, 0xb8 bytes.
class CMatchOptionList {
public:
    CMatchOptionList(CMenuManager *InManager);
    virtual ~CMatchOptionList();
    virtual bool AddOptions(bool bPassword, bool bName, bool bPlayerName);
    virtual bool RemoveOptions();                                                   // 0x2514a0

    bool FindWidgets(magma::Page *Page);
    bool OnActivate(magma::Widget &Widget);
    bool Store(FSessionSettings *Settings);                                          // 0x2514c0
    void Load(const FSessionSettings *Settings);                                    // 0x2515e0
    void Show(bool bShow, bool bPassword, bool bName, bool bPlayerName);            // 0x251780

    INT bStored;                                    // 0x04
    magma::List *List;                              // 0x08
    CSessionNameOption *NameOption;                 // 0x0c
    CSessionPasswordOption *PasswordOption;         // 0x10
    COptionList Options;                            // 0x14
    CMatchOptions Values;                           // 0x30
    CMenuManager *Manager;                          // 0xb0
    bool bOffersAll;                                // 0xb4, each option can be left open
};

#endif // CAMPAIGN_MENUS_MATCH_OPTION_LIST_H
