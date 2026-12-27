// inventory_page.h -- the page on which the player chooses an item while the key is held
//
// The names are invented, except those of the widgets and pages, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_INVENTORY_PAGE_H
#define CAMPAIGN_MENUS_INVENTORY_PAGE_H

#include "listeners.h"
#include "magma_interaction.h"
#include "menu_manager.h"
#include "../actor/pawns.h"
#include "../engine/engine.h"
#include "../sound/audio_subsystem.h"

class AEInventoryItem;

// What such a page does for any number of items. Vtables at VA 0x110e0c38 and 0x110e0c1c.
class CInventoryPage : public CMenuListener {
public:
    CInventoryPage(CMenuManager *InManager);
    virtual ~CInventoryPage() {}
    virtual bool OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event);
    virtual bool OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);

    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool IsShown();
    virtual bool FindWidgets() = 0;
    virtual bool SetTexts() = 0;
    // Reads what the player carries and shows it.
    virtual bool UpdateItems() = 0;
    virtual void ClearItems() = 0;
    virtual bool Move(INT Direction) = 0;

protected:
    enum { MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN };

    bool HasController();                           // 0x274c90
    bool UseSelection();                            // 0x274d30
    magma::Material *FindIcon(AEInventoryItem *Item);           // 0x2750c0
    FString GetItemName(AEInventoryItem *Item);     // 0x275240
    void PlaySound(USound *Sound)                   // 0x235490
    {
        UAudioSubsystem *Audio = Manager->GetAudio();
        if (Audio)
            Audio->PlaySound(Manager->GetController()->Pawn, Sound, 3, 0, 0, 0, 0);
    }

    CMenuManager *Manager;                          // 0x10
    magma::Package *Package;                        // 0x14
    magma::Page *Page;                              // 0x18
    magma::Material *ShareIcon;                     // 0x1c
    AEInventoryItem *SelectedItem;                  // 0x20
    magma::Point CursorPosition;                    // 0x24
    bool bVisible;                                  // 0x28, the page waits a moment
    bool bSoundPlayed;                              // 0x29
    FLOAT ActiveSeconds;                            // 0x2c
};

// P_QuickInventory_pc: 0x7c bytes. Vtables at VA 0x110e0ca8 and 0x110e0c90.
class CQuickInventoryPage : public CInventoryPage {
public:
    CQuickInventoryPage(CMenuManager *InManager);
    virtual ~CQuickInventoryPage();
    virtual bool OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseEnter(magma::Widget &Widget);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual bool SetTexts();
    virtual bool UpdateItems();
    virtual void ClearItems();
    virtual bool Move(INT Direction);

private:
    enum { ITEM_SLOTS = 7, AMMO_SLOTS = 5 };

    bool IsAmmoSlot(magma::Widget *Widget);         // 0x235870
    bool HasActiveLauncher(AEInventoryItem *Item);  // 0x235980
    void HideSlots();                               // 0x235750
    // Puts an item into a slot and links the slot to those around it.
    void SetSlot(magma::Widget *Slot, magma::Widget *Previous, magma::Widget *Gun, AEInventoryItem *Item);
    bool ShowItems();                               // 0x235a40
    bool ShowAmmo();                                // 0x235ac0
    void EnableItems(bool bLauncherOnly);           // 0x235b70
    bool SelectSlot(magma::Widget &Widget);         // 0x235e10
    void SetNameText(AEInventoryItem *Item);        // 0x236ad0
    void SetAmmoText(AEInventoryItem *Item);        // 0x236c50

    bool bOpened;                                   // 0x30
    magma::Child *NameLabel;                        // 0x34
    magma::Child *AmmoLabel;                        // 0x38
    magma::Child *GunArea;                          // 0x3c
    TArray<magma::Widget *> ItemSlots;              // 0x40
    TArray<magma::Widget *> AmmoSlots;              // 0x4c, those of the launcher
    TArray<AEInventoryItem *> Items;                // 0x58
    TArray<AEInventoryItem *> Ammo;                 // 0x64
    INT ItemIndex;                                  // 0x70
    INT AmmoIndex;                                  // 0x74
    bool bLauncher;                                 // 0x78, the selected gun fires what is in Ammo
};

#endif // CAMPAIGN_MENUS_INVENTORY_PAGE_H
