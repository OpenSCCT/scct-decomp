// menu_localize.cpp -- translates the texts of a menu taken from the resources
#include "../build.h"
#include "../../unreal_types.h"
#include "../lib/unicows/windows_dispatch_types.h"
#include "../core/app_memzero.h"
#include "../core/windows_gdi_types.h"

struct tagMENUITEMINFOW {
    UINT cbSize, fMask, fType, fState, wID;
    HMENU hSubMenu;
    HBITMAP hbmpChecked, hbmpUnchecked;
    DWORD dwItemData;
    LPWSTR dwTypeData;
    UINT cch;
    HBITMAP hbmpItem;
};
struct tagMENUITEMINFOA {
    UINT cbSize, fMask, fType, fState, wID;
    HMENU hSubMenu;
    HBITMAP hbmpChecked, hbmpUnchecked;
    DWORD dwItemData;
    LPSTR dwTypeData;
    UINT cch;
    HBITMAP hbmpItem;
};

extern "C" {
__declspec(dllimport) INT __stdcall GetMenuItemCount(HMENU Menu);
__declspec(dllimport) BOOL __stdcall GetMenuItemInfoW(HMENU Menu, UINT Item, BOOL bByPosition,
    LPMENUITEMINFOW Info);
__declspec(dllimport) BOOL __stdcall SetMenuItemInfoW(HMENU Menu, UINT Item, BOOL bByPosition,
    LPCMENUITEMINFOW Info);
}

// A Unicode system never makes the ANSI call, which needs the text converted.
extern "C" void *__cdecl _alloca(unsigned int Size);
extern "C" __declspec(dllimport) BOOL __stdcall SetMenuItemInfoA(HMENU Menu, UINT Item,
    BOOL bByPosition, const tagMENUITEMINFOA *Info);
extern "C" void *__cdecl memcpy(void *Dest, const void *Source, unsigned int Count);
INT winGetSizeANSI(const TCHAR *Source);
char *winToANSI(char *Dest, const TCHAR *Source, INT Count);
#define GUnicodeOS 1
#define TCHAR_TO_ANSI(str) \
    winToANSI((char *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))

const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt, UBOOL bOptional);

// LocalizeSubMenu: replaces every text that is an ID_ key, in this menu and those below it.
void LocalizeSubMenu(HMENU Menu, const TCHAR *Name, const TCHAR *Package)
{
    enum { MIIM_SUBMENU = 4, MIIM_TYPE = 16 };
    for (INT i = GetMenuItemCount(Menu) - 1; i >= 0; i--) {
        MENUITEMINFOW Info;
        TCHAR Text[1024];
        appMemzero(&Info, sizeof(Info));
        Info.cbSize = sizeof(Info);
        Info.fMask = MIIM_TYPE | MIIM_SUBMENU;
        Info.cch = 1024;
        Info.dwTypeData = Text;
        GetMenuItemInfoW(Menu, i, 1, &Info);
        const TCHAR *Key = Info.dwTypeData;
        if (Key && Key[0] == 'I' && Key[1] == 'D' && Key[2] == '_') {
            Info.dwTypeData = (TCHAR *)Localize(Name, Key, Package, 0, 0);
            if (GUnicodeOS) {
                SetMenuItemInfoW(Menu, i, 1, &Info);
            } else {
                tagMENUITEMINFOA AnsiInfo;
                memcpy(&AnsiInfo, &Info, sizeof(AnsiInfo));
                AnsiInfo.dwTypeData = TCHAR_TO_ANSI(Info.dwTypeData);
                SetMenuItemInfoA(Menu, i, 1, &AnsiInfo);
            }
        }
        if (Info.hSubMenu)
            LocalizeSubMenu(Info.hSubMenu, Name, Package);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LocalizeSubMenu(HMENU *Menus, const TCHAR **Texts)
{
    LocalizeSubMenu(Menus[0], Texts[0], Texts[1]);
    LocalizeSubMenu(Menus[1], Texts[2], Texts[3]);
}
