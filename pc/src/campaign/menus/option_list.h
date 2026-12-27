// option_list.h -- a list whose lines are options, each with a title and a value
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_OPTION_LIST_H
#define CAMPAIGN_MENUS_OPTION_LIST_H

#include "menu_manager.h"
#include "value_popup.h"

class COption;
struct FSessionOptions;
struct FSessionSettings;

// Hears that a list of options shows new values.
class COptionListListener {
public:
    virtual void OnOptionsChanged() = 0;
};

// Owns the options that a list on a page shows. Vtable at VA 0x110e74cc, 0x1c bytes.
class COptionList {
public:
    COptionList(CMenuManager *InManager);
    virtual ~COptionList();

    void Empty();                                                                   // 0x276120
    void AddOption(COption *Option);                                                // 0x2762d0
    void LoadOptions(const FSessionOptions *Options);                                 // 0x275b80
    void LoadSettings(const FSessionSettings *Settings);                            // 0x275bb0
    void FromProfile(CPlayerProfile *Profile);                                      // 0x275b50
    void ToProfile(CPlayerProfile *Profile);                                        // 0x275b20
    void Store(FSessionOptions *Options);                                           // 0x275be0
    void Show(magma::List *List);                                                   // 0x275f50
    void Edit(magma::List *List, COptionListListener *InListener);                  // 0x275e30
    void Refresh();                                                                 // 0x2762a0
    static void ShowValues(magma::List *List);                                      // 0x275e90
    static void SelectNext(magma::List *List);                                      // 0x276060
    static void SelectPrevious(magma::List *List);                                  // 0x2760c0
    // Opens the window that offers values, or the one that takes a text.
    // 0x275a60
    void OfferValues(const TArray<FString> &Values, INT Selected, COptionListener *InListener);
    void AskText(const FString &Text, INT MaxLength, COptionListener *InListener);  // 0x275a70

    CMenuManager *GetManager() const { return Manager; }

private:
    TArray<COption *> Options;                      // 0x04
    magma::List *EditedList;                        // 0x10, while a value is chosen
    COptionListListener *Listener;                  // 0x14
    CMenuManager *Manager;                          // 0x18
};

#endif // CAMPAIGN_MENUS_OPTION_LIST_H
