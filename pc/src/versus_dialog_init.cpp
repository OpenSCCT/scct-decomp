// versus_dialog_init.cpp -- how a dialog takes over the controls of its template
#include "versus_wizard_dialog.h"

#define GWL_WNDPROC (-4)

extern "C" {
__declspec(dllimport) HWND __stdcall GetDlgItem(HWND Dialog, INT Id);
__declspec(dllimport) LONG __stdcall GetWindowLongW(HWND Window, INT Index);
__declspec(dllimport) LONG __stdcall SetWindowLongW(HWND Window, INT Index, LONG Value);
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

extern const TCHAR FArrayAddTag[];          // L"FArray::Add"
extern const TCHAR FArrayTag[];             // L"FArray"

// Every window that exists.
extern TArray<WWindow *> GWindows;

// FAKEMATCH: TArray<WWindow *>::AddItem. The link expands FArray::Add here and calls it in other
// functions, so this copy has the body of both.
inline void AddWindow(TArray<WWindow *> &A, WWindow *Window)
{
    INT Index = A.ArrayNum;
    if (++A.ArrayNum > A.ArrayMax) {
        A.ArrayMax = A.ArrayNum + 3 * A.ArrayNum / 8 + 32;
        if (!A.Data)
            A.Data = GMalloc->Malloc(A.ArrayMax * sizeof(WWindow *), FArrayAddTag);
        else
            A.Data = GMalloc->Realloc(A.Data, A.ArrayMax * sizeof(WWindow *), FArrayTag);
    }
    A(Index) = Window;
}

// WDialog::OnInitDialog: the controls the dialog declares get the windows of its template, whose
// messages pass through WWindow::StaticProc from then on; then its texts are translated.
void WDialog::OnInitDialog()
{
    SendMessageX(hWnd, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 1);
    for (INT i = 0; i < Controls.Num(); i++) {
        WControl *Control = Controls(i);
        Control->hWnd = GetDlgItem(*this, Control->ControlId);
        AddWindow(GWindows, Control);
        Control->WindowDefWndProc = (WNDPROC)GetWindowLongW(Control->hWnd, GWL_WNDPROC);
        SetWindowLongW(Control->hWnd, GWL_WNDPROC, (LONG)StaticProc);
    }
    for (INT j = 0; j < Controls.Num(); j++)
        Controls(j)->VirtualSlot34();

    TCHAR Section[256];
    appSprintf(Section, L"IDDIALOG_%s", *PersistentName);
    LocalizeText(Section, GetPackageName());
}
