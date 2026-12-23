// interaction_tick.cpp -- the state of the menus' interaction, and how it passes the frame
// time on
#include "../../materials/texture_layout.h"
#include "../../engine/interaction_types.h"
#include "interface_interaction.h"
#include "../../menus/mgm_menu_system.h"

// UMagmaInteraction::SetInHud
void UMagmaInteraction::SetInHud(BYTE bNewInHud)
{
    bInHud = bNewInHud;
}

// UMagmaInteraction::IsInMenus
BYTE UMagmaInteraction::IsInMenus() const
{
    return bInMenus;
}

// UMagmaInteraction::NativeTick
void UMagmaInteraction::NativeTick(FLOAT DeltaTime)
{
    Tick(DeltaTime);
}

// UMagmaInteraction::Tick
void UMagmaInteraction::Tick(FLOAT DeltaTime)
{
    GMgmMenuSystem->Pages.Tick(DeltaTime);
}
