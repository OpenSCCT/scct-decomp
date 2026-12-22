// versus_menu_manager_constructor.cpp -- UMenuManager: construction
#include "versus_menu_manager.h"

extern ANSICHAR MenusFolder[]; // "..\\Menus"

// UMenuManager::UMenuManager
UMenuManager::UMenuManager() : MenuPath(MenusFolder), unk_48(0), unk_4c(0)
{
}
