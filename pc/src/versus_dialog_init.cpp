// versus_dialog_init.cpp -- how a dialog takes over the controls of its template
#include "versus_wizard_dialog.h"
#include "versus_window_globals.h"

#define GWL_WNDPROC (-4)

extern "C" {
__declspec(dllimport) HWND __stdcall GetDlgItem(HWND Dialog, INT Id);
__declspec(dllimport) LONG __stdcall GetWindowLongW(HWND Window, INT Index);
__declspec(dllimport) LONG __stdcall SetWindowLongW(HWND Window, INT Index, LONG Value);
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// WDialog::OnInitDialog: the controls the dialog declares get the windows of its template, whose
// messages pass through WWindow::StaticProc from then on; then its texts are translated.
void WDialog::OnInitDialog()
{
    SendMessageX(hWnd, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 1);
    for (INT i = 0; i < Controls.Num(); i++) {
        WControl *Control = static_cast<WControl *>(Controls(i));
        Control->hWnd = GetDlgItem(*this, Control->ControlId);
        GWindows.AddItem(Control);
        Control->WindowDefWndProc = (WNDPROC)GetWindowLongW(Control->hWnd, GWL_WNDPROC);
        SetWindowLongW(Control->hWnd, GWL_WNDPROC, (LONG)StaticProc);
    }
    for (INT j = 0; j < Controls.Num(); j++)
        Controls(j)->VirtualSlot34();

    TCHAR Section[256];
    appSprintf(Section, L"IDDIALOG_%s", *PersistentName);
    LocalizeText(Section, GetPackageName());
}
