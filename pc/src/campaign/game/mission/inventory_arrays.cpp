// inventory_arrays.cpp -- the functions of the item lists of UEInventory
#include "../objects/gameplay_object.h"
#include "../objects/inventory_item.h"
#include "inventory.h"

// TArray<FInvItemInfo>::Remove
template void TArray<FInvItemInfo>::Remove(INT Index, INT Count);

// operator new: makes room for one more item in a list
template void *operator new(size_t Size, TArray<AEInventoryItem *> &Array);

// TArray<AEInventoryItem *>::operator=
template TArray<AEInventoryItem *> &TArray<AEInventoryItem *>::operator=(
    const TArray<AEInventoryItem *> &Other);
