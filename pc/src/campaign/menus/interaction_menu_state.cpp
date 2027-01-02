// interaction_menu_state.cpp -- what the menu with the actions at hand does at the moment
#include "in_game_pages.h"

// CInteractionMenu::IsOpen -- whether the menu is shown and still plays. The name is invented.
UBOOL CInteractionMenu::IsOpen()
{
    return Page && IsShown() && Page->IsPlaying();
}
