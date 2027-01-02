// player_item_list_native.cpp -- the script native of AEPlayerController that lists the inventory items
// Its name and number come from the retail script packages.

#include "../../core/compiled_out_check.h"
#include "../../core/fstring_inline.h"
#include "../../object/object_iterator.h"
#include "../../script/script_params.h"
#include "../objects/inventory_item.h"
#include "echelon_player_controller.h"

// AEPlayerController::execListItemsNative (0x2d28a0) -- script native 1165. Lists the classes of the inventory items
// that are loaded, each of them once. The build writes the list nowhere.
void AEPlayerController::execListItemsNative(FFrame &Stack, void *const Result)
{
    P_FINISH;

    TArray<FString> Names;
    for (TObjectIterator<AEInventoryItem> It; It; ++It) {
        check(*It);
        FString Name(*It->GetClass()->Name);
        if (Names.FindItemIndex(Name) == -1) {
        Names.AddZeroed();
            Names.Last() = Name;
        }
    }
}
