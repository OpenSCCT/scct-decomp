// menus_classes.cpp -- the Menus package constructs its UClass object
#include "menu_manager.h"
#include "../object/class_registration.h"

// RegisterMenusClasses
void RegisterMenusClasses()
{
    REGISTER_CLASS(UMenuManager, 0x54, 0x4, UMenuManagerSubsystem, UObject,
                   NAME_MenuManager, NAME_Menus);
}
