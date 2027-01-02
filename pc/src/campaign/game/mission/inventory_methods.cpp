// inventory_methods.cpp -- UEInventory: what a player carries
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../level/level.h"
#include "../objects/inventory_item.h"
#include "../ai/ai_controller.h"
#include "../player/echelon_player_controller.h"
#include "inventory.h"

// UEInventory::GetSelectedItem: the item in one hand or the other. The C++ block of the script
// class declares it.
AEInventoryItem *UEInventory::GetSelectedItem(const UBOOL &bPrimary) const
{
    if (!bPrimary)
        return BackPackPrimSelectedItem;
    return BackPackSecSelectedItem;
}

// IsOfClass: whether an object belongs to a class with a name or to a child of it. The name is
// invented.
static inline UBOOL IsOfClass(UObject *Object, FName ClassName)
{
    for (UClass *Class = Object->GetClass(); Class; Class = (UClass *)Class->SuperField)
        if (Class->GetFName() == ClassName)
            return 1;
    return 0;
}

// UEInventory::GetItemInfoByClass: the list with the items of a kind. The C++ block of the script
// class declares it.
FInvItemInfo *UEInventory::GetItemInfoByClass(FName ClassName)
{
    if (ClassName == NAME_None)
        return 0;
    for (INT i = 0; i < InventoryList.Num(); i++) {
        if (InventoryList(i).Items.Num() && IsOfClass(InventoryList(i).Items(0), ClassName))
            return &InventoryList(i);
    }
    return 0;
}

// UEInventory::GetItemByClass: the last item of a kind. The C++ block of the script class declares
// it.
AEInventoryItem *UEInventory::GetItemByClass(FName ClassName)
{
    AEInventoryItem *Item = 0;
    FInvItemInfo *Info = GetItemInfoByClass(ClassName);
    if (Info)
        Item = Info->Items(Info->Items.Num() - 1);
    return Item;
}

// UEInventory::Possesses: whether the item is among those that the player carries.
// The C++ block of the script class declares it.
UBOOL UEInventory::Possesses(AEInventoryItem *item)
{
    if (!item)
        return 0;
    FInvItemInfo *Info = GetItemInfoByClass(item->GetClass()->GetFName());
    for (INT i = 0; Info && i < Info->Items.Num(); i++)
        if (Info->Items(i) == item)
            return 1;
    return 0;
}

// UEInventory::UnEquipItem: puts an item away and remembers it. The C++ block of the script class
// declares it.
void UEInventory::UnEquipItem(AEInventoryItem *item, const UBOOL &bNoUpdate,
    AEInventoryItem *newItem)
{
    if (!item)
        return;
    AEPlayerController *EPC;
    if (Owner && ((APawn *)Owner)->Controller && ((APawn *)Owner)->Controller->bIsPlayer)
        EPC = (AEPlayerController *)((APawn *)Owner)->Controller;
    else
        EPC = 0;
    if (!newItem || item->GetClass() != newItem->GetClass())
        PreviousEquipedItem = item;
    UBOOL bSameClass = 0;
    if (newItem)
        bSameClass = item->GetClass() == newItem->GetClass();
    if (item == BackPackPrimSelectedItem) {
        BackPackPrimSelectedItem->eventUnSelect(this, bSameClass);
        BackPackPrimSelectedItem = 0;
        if (EPC && !bNoUpdate)
            EPC->eventChangeHandObject(0, 0);
    } else if (item == BackPackSecSelectedItem) {
        BackPackSecSelectedItem->eventUnSelect(this, bSameClass);
        BackPackSecSelectedItem = 0;
    }
}

// UEInventory::AddOneItem: adds an item to one of the lists. The C++ block of the script class
// declares it.
void UEInventory::AddOneItem(AEInventoryItem *Item, INT ListIndex)
{
    Item->Quantity = InventoryList(ListIndex).Items.AddItem(Item) + 1;
    Item->eventAddedToInventory();
}

// UEInventory::RemoveAllItems: takes everything away and destroys the last item of each kind. The
// C++ block of the script class declares it.
void UEInventory::RemoveAllItems()
{
    while (InventoryList.Num()) {
        AEInventoryItem *Item = InventoryList(0).Items(InventoryList(0).Items.Num() - 1);
        RemoveItem(Item, 0, 1);
        Item->XLevel->DestroyActor(Item);
    }
}

// UEInventory::EmptyInventory: takes everything away and destroys it. The C++ block of the script
// class declares it.
void UEInventory::EmptyInventory()
{
    TArray<AEInventoryItem *> Removed;
    for (INT i = 0; i < InventoryList.Num(); i++) {
        for (INT j = 0; j < InventoryList(i).Items.Num(); j++) {
            AEInventoryItem *Item = InventoryList(i).Items(j);
            Removed.AddItem(Item);
        }
    }
    while (InventoryList.Num() > 0) {
        AEInventoryItem *Item = InventoryList(0).Items(InventoryList(0).Items.Num() - 1);
        RemoveItem(Item, -1, 1);
    }
    for (INT k = 0; k < Removed.Num(); k++) {
        AEInventoryItem *Item = Removed(k);
        Owner->XLevel->DestroyActor(Item);
    }
}

// UEInventory::execGetSelectedItem: script native. The item in one hand or the other.
void UEInventory::execGetSelectedItem(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bPrimary);
    P_FINISH;

    *(AEInventoryItem **)Result = GetSelectedItem(bPrimary);
}

// UEInventory::execGetItemByClass: script native. The last item of a kind.
void UEInventory::execGetItemByClass(FFrame &Stack, void *const Result)
{
    P_GET_NAME(ClassName);
    P_FINISH;

    *(AEInventoryItem **)Result = GetItemByClass(ClassName);
}

// UEInventory::execUnEquipItem: script native. Puts an item away.
void UEInventory::execUnEquipItem(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEInventoryItem, Item);
    P_GET_UBOOL(bNoUpdate);
    P_GET_OBJECT(AEInventoryItem, NewItem);
    P_FINISH;

    UnEquipItem(Item, bNoUpdate, NewItem);
}

// UEInventory::execRemoveItem: script native. Takes some pieces of an item, or all of them.
void UEInventory::execRemoveItem(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEInventoryItem, Item);
    P_GET_INT_OPTX(Quantity, 1);
    P_GET_UBOOL(bRemoveAll);
    P_FINISH;

    RemoveItem(Item, Quantity, bRemoveAll);
}
