// dropped_attachments.cpp -- how AEPawn lets go of what an animation attached

#include "echelon_pawn_views.h"
#include "../mission/inventory.h"
#include "../objects/weapon.h"

// AEPawn::DropDummyAttachItems (0x281c80) -- lets everything fall that an animation attached. The script names it.
void AEPawn::DropDummyAttachItems()
{
    for (INT i = 0; i < Attached.Num(); i++) {
        AActor *Item = Attached(i);
        if (Item && Item->bIsGamePlayObject && Item->AttachmentAnimation != -1) {
            DropAttachedItem(Item);
            if (Item->IsA(AEWeapon::StaticClass())) {
                FullInventory->RemoveItem((AEInventoryItem *)Item, 1, 1);
                Item->GotoState(FName(L"s_Dying"));
                CurrentWeapon = 0;
            }
            i--;
        }
    }
}
