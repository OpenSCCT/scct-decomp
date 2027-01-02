// coop_shared_item.cpp -- AECoopShareEquipment::GetItemToShare
// The name comes from the C++ block of the class in the scripts.

#include "../../object/class.h"
#include "../mission/inventory.h"
#include "../objects/inventory_item.h"
#include "../objects/launcher_attach.h"
#include "../objects/main_gun.h"
#include "../objects/secondary_ammo.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "coop_share_equipment.h"

// AECoopShareEquipment::GetItemToShare (0x2ffa80) -- what the player can hand over: the item in his hand, or what the
// launcher of his gun is loaded with.
AEInventoryItem *AECoopShareEquipment::GetItemToShare()
{
    AEInventoryItem *Item = ((AEPlayerController *)Owner)->EPawn->FullInventory->GetSelectedItem(1);
    if (!Item)
        return 0;
    if (Item->bShareable)
        return Item;
    if (Item->IsA(AEMainGun::StaticClass())) {
        AELauncherAttach *Launcher = ((AEMainGun *)Item)->Launcher;
        if (Launcher && Launcher->SecondaryAmmo && Launcher->SecondaryAmmo->bShareable)
            return Launcher->SecondaryAmmo;
    }
    return 0;
}
