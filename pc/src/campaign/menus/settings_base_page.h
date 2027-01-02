// settings_base_page.h -- what the pages of the settings have in common
//
// The names are invented, except those of the widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_SETTINGS_BASE_PAGE_H
#define CAMPAIGN_MENUS_SETTINGS_BASE_PAGE_H

#include "page.h"

// The message that asks whether to save before the settings close.
enum { MESSAGE_SaveSettings = 0x12d };

// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CSettingsManager {
public:
    virtual ~CSettingsManager();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void SaveSettings();
    virtual bool AreSettingsChanged();
    virtual void RestoreSettings();
};

// A page of the settings: 0x44 bytes. Vtables at VA 0x110e5c98, 0x110e5c80 and 0x110e5c74.
class CSettingsPage : public CMenuPage {
public:
    CSettingsPage(CMenuManager *InManager);             // 0x264560
    virtual ~CSettingsPage();                           // 0x264760
    virtual bool OnActivate(magma::Widget &Widget);     // 0x264790
    virtual bool OnEscape(magma::Widget &Widget);       // 0x264840
    virtual void OnMessageAccepted(INT Message);        // 0x2646b0
    virtual void OnMessageCanceled(INT Message);        // 0x2646e0
    virtual bool Open(magma::Package *InPackage);       // 0x264590
    virtual bool Close();                               // 0x264690
    virtual void SetTexts();                            // 0x2645c0
    virtual bool IsChanged() { return bChanged; }       // 0x2599c0
    // Uses and keeps what the page shows.
    virtual void Save() = 0;
    // Shows what is in use.
    virtual void Refresh() = 0;
    // Shows what the game came with.
    virtual void ShowDefaults() = 0;
    virtual void VirtualSlot23() {}                     // 0x25c110

    CSettingsManager *GetSettings() { return (CSettingsManager *)Manager; }

protected:
    bool bChanged;                                      // 0x40
};

#endif // CAMPAIGN_MENUS_SETTINGS_BASE_PAGE_H
