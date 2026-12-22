// versus_dialog_window.cpp -- showing a dialog and finding its texts
#include "versus_wizard_dialog.h"

#define SW_HIDE 0
#define SW_SHOW 5
#define SW_RESTORE 9

extern "C" {
__declspec(dllimport) INT __stdcall IsIconic(HWND Window);
__declspec(dllimport) INT __stdcall SetForegroundWindow(HWND Window);
__declspec(dllimport) INT __stdcall EnumChildWindows(HWND Parent,
    INT (__stdcall *Function)(HWND Window, LONG Param), LONG Param);
}

INT __stdcall LocalizeTextEnumProc(HWND Window, LONG Param);

// Where the texts of a dialog are looked up; the name is ours.
struct FLocalizeSource {
    const TCHAR *Section;
    const TCHAR *Package;
    WWindow *Window;
};

// WDialog::LocalizeText
void WDialog::LocalizeText(const TCHAR *Section, const TCHAR *Package)
{
    FLocalizeSource Source;
    Source.Section = Section;
    Source.Package = Package;
    Source.Window = this;
    EnumChildWindows(*this, LocalizeTextEnumProc, (LONG)&Source);
    LocalizeTextEnumProc(*this, (LONG)&Source);
}

// WDialog::Show
void WDialog::Show(UBOOL bShow)
{
    unk_2c[0] = bShow;
    ShowWindow(hWnd, bShow ? IsIconic(hWnd) ? SW_RESTORE : SW_SHOW : SW_HIDE);
    if (bShow)
        SetForegroundWindow(hWnd);
}

// WProperties::Show
void WProperties::Show(UBOOL bShow)
{
    unk_2c[0] = bShow;
    ShowWindow(hWnd, bShow ? IsIconic(hWnd) ? SW_RESTORE : SW_SHOW : SW_HIDE);
    if (unk_2c[0])
        SetForegroundWindow(hWnd);
}
