#include "unreal_containers.h"
#include "versus_mgm_hud_pages.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include "versus_mgm_hud_context.h"

ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Destination);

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
