// inventory.h -- UEInventory
#ifndef CAMPAIGN_GAME_MISSION_INVENTORY_H
#define CAMPAIGN_GAME_MISSION_INVENTORY_H

#include "../../object/object.h"

class AActor;
class AEInventoryItem;

enum eInvCategory {
    CAT_NONE,
    CAT_PERMANENT,
    CAT_MAINGUN,
    CAT_GADGETS,
    CAT_ITEMS,
};

// Echelon.EInventory.InvItemInfo: 0x10 bytes
struct FInvItemInfo {
    TArray<AEInventoryItem *> Items;
    INT SlotId;
};

// Echelon.EInventory: 0x44 bytes, 24 virtual functions
class UEInventory : public UObject {
public:
    AActor *Owner;
    TArrayNoInit<FInvItemInfo> InventoryList;
    AEInventoryItem *BackPackPrimSelectedItem;
    AEInventoryItem *BackPackSecSelectedItem;
    AEInventoryItem *PreviousEquipedItem;

    virtual ~UEInventory() { ConditionalDestroy(); }

    void AddInventoryItem(AEInventoryItem *Item);
    UBOOL CanAddItem(AEInventoryItem *Item);
    void RemoveItem(AEInventoryItem *Item, INT Quantity, UBOOL bRemoveAll);
    void RemoveAllItems();
    FInvItemInfo *GetItemInfoByClass(FName ClassName);
    AEInventoryItem *GetItemByClass(FName ClassName);
    UBOOL Possesses(AEInventoryItem *item);
    void AddOneItem(AEInventoryItem *Item, INT ListIndex);
    UBOOL IsSelected(AEInventoryItem *item) const
    {
        return item == BackPackPrimSelectedItem || item == BackPackSecSelectedItem;
    }
    void SetSelectedItem(AEInventoryItem *item);
    AEInventoryItem *GetSelectedItem(const UBOOL &bPrimary = 1) const;
    void UnEquipItem(AEInventoryItem *item, const UBOOL &bNoUpdate = 0,
        AEInventoryItem *newItem = 0);
    void SetPreviousItem();
    void EmptyInventory();

    // Functions that scripts call.
    void execAddInventoryItem(FFrame &Stack, void *const Result);
    void execCanAddItem(FFrame &Stack, void *const Result);
    void execRemoveItem(FFrame &Stack, void *const Result);
    void execGetItemByClass(FFrame &Stack, void *const Result);
    void execSetSelectedItem(FFrame &Stack, void *const Result);
    void execGetSelectedItem(FFrame &Stack, void *const Result);
    void execUnEquipItem(FFrame &Stack, void *const Result);
    void execRemoveAllItems(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(UEInventory, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_INVENTORY_H
