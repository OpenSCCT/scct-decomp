// mgm_open_screen.cpp -- opening a menu screen

#include "../core/containers.h"
#include "mgm_hud_pages.h"
#include "../magma/files.h"
#include "../magma/children.h"
#include "mgm_hud_context.h"

ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Destination);

// OpenMgmScreen
void OpenMgmScreen(MgmScreen *Screen, UBOOL TopLevel, UBOOL DeleteOnClose)
{
    Screen->TopLevel = TopLevel;
    if (!Screen->Package) {
        const TCHAR *Name = *Screen->PackageName;
        FMagmaManager *Menu = GMgmMenuSystem;
        Screen->Package = FindMgmPackage(Menu->Packages, appToAnsi(Name, 0));
    }

    Screen->Page = static_cast<MgmPage *>(FindMgmArea(Screen->Package, MgmNameId(appToAnsi(*Screen->PageName, 0))));
    if (Screen->Page) {
        Screen->InitResources();
        GMgmScreens[++GMgmScreenIndex] = Screen;
        Screen->DeleteOnClose = DeleteOnClose;
        GMgmMenuSystem->Pages.PushPage(Screen->Page, TopLevel != 0, 0);
    }
}
