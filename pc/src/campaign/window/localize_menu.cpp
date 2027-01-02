// localize_menu.cpp -- puts the texts of a language into a menu
#include "window_api.h"
#include "../core/app_text.h"
#include "../core/containers.h"

#define MIIM_SUBMENU 0x04
#define MIIM_TYPE 0x10
#define IS_TEXT_KEY(Text) ((Text)[0] == 'I' && (Text)[1] == 'D' && (Text)[2] == '_')

// LocalizeSubMenu: replaces each text that starts with ID_ by the text of that key, in the menus below as well. The
// name is that of Versus.
void LocalizeSubMenu(HMENU Menu, const TCHAR *Name, const TCHAR *Package)
{
    for (INT i = GetMenuItemCount(Menu) - 1; i >= 0; i--) {
        if (GUnicode && !GUnicodeOS) {
            MENUITEMINFOA Info;
            ANSICHAR Text[1024];
            appMemzero(&Info, sizeof(Info));
            Info.cbSize = sizeof(Info);
            Info.fMask = MIIM_TYPE | MIIM_SUBMENU;
            Info.cch = ARRAY_COUNT(Text);
            Info.dwTypeData = Text;
            GetMenuItemInfoA(Menu, i, 1, &Info);
            const ANSICHAR *Key = Info.dwTypeData;
            if (Key && IS_TEXT_KEY(Key)) {
                Info.dwTypeData = TCHAR_TO_ANSI(Localize(Name, appFromAnsi(Key), Package, 0, 0, 1));
                SetMenuItemInfoA(Menu, i, 1, &Info);
            }
            if (Info.hSubMenu)
                LocalizeSubMenu(Info.hSubMenu, Name, Package);
        } else {
            MENUITEMINFOW Info;
            TCHAR Text[1024];
            appMemzero(&Info, sizeof(Info));
            Info.cbSize = sizeof(Info);
            Info.fMask = MIIM_TYPE | MIIM_SUBMENU;
            Info.cch = ARRAY_COUNT(Text);
            Info.dwTypeData = Text;
            GetMenuItemInfoW(Menu, i, 1, &Info);
            const TCHAR *Key = Info.dwTypeData;
            if (Key && IS_TEXT_KEY(Key)) {
                Info.dwTypeData = (TCHAR *)Localize(Name, Key, Package, 0, 0, 1);
                SetMenuItemInfoW(Menu, i, 1, &Info);
            }
            if (Info.hSubMenu)
                LocalizeSubMenu(Info.hSubMenu, Name, Package);
        }
    }
}
