// inventory_item.h -- AEInventoryItem
#ifndef CAMPAIGN_GAME_OBJECTS_INVENTORY_ITEM_H
#define CAMPAIGN_GAME_OBJECTS_INVENTORY_ITEM_H

#include "gameplay_object.h"
#include "../event_names.h"

class UEInventory;
class AController;

// Echelon.EInventoryItem: 0x428 bytes, 180 virtual functions
class AEInventoryItem : public AEGameplayObject {
public:
    FStringNoInit ItemName;
    BYTE Category;  // eInvCategory
    INT Quantity;
    INT PackQuantity;
    DWORD bEquipable : 1;
    FName PrevAttachmentBone;
    FLOAT PrevAttachmentAlpha;
    AController *Controller;
    DWORD bShareable : 1;

    virtual ~AEInventoryItem() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void CheckForErrors();
    virtual void GetPrevAttachTag(FName &PrevAttachName, FLOAT &PrevAttachAlpha, FLOAT &Speed);
    virtual void SetPrevAttachAlpha(FLOAT NewAttachAlpha);
    virtual void BackupAttachBone();

    // Events that the scripts define.
    void eventSelect(UEInventory *Inv)
    {
        struct {
            UEInventory *Inv;
        } Parms;
        Parms.Inv = Inv;
        ProcessEvent(FindFunctionChecked(ECHELON_Select), &Parms);
    }
    void eventAddedToInventory()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_AddedToInventory), 0);
    }
    void eventProcessUseItem()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ProcessUseItem), 0);
    }
    void eventUnSelect(UEInventory *Inv, UBOOL bSameClass)
    {
        struct {
            UEInventory *Inv;
            UBOOL bSameClass;
        } Parms;
        Parms.Inv = Inv;
        Parms.bSameClass = bSameClass;
        ProcessEvent(FindFunctionChecked(ECHELON_UnSelect), &Parms);
    }
    UBOOL eventCanAddThisItem(AEInventoryItem *ItemToAdd)
    {
        struct {
            AEInventoryItem *ItemToAdd;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.ItemToAdd = ItemToAdd;
        ProcessEvent(FindFunctionChecked(ECHELON_CanAddThisItem), &Parms);
        return Parms.ReturnValue;
    }
    void eventUseItem()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_UseItem), 0);
    }
    void eventRemovedFromInventory()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_RemovedFromInventory), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEInventoryItem, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_INVENTORY_ITEM_H
