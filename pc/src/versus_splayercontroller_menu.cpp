// versus_splayercontroller_menu.cpp -- how the player controller opens and closes the menus
#include "versus_sbase_launchers_layout.h"

// SBase.SPlayerController.OpenMagmaMenu
void ASPlayerController::execOpenMagmaMenu(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Menu);
    P_FINISH;
    GGlobalContext->Menus->OpenMenu(Menu);
}

// SBase.SPlayerController.CloseMagmaMenu
void ASPlayerController::execCloseMagmaMenu(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    GGlobalContext->Menus->CloseMenu();
}
