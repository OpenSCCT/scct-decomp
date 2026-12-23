// versus_window_default_events.cpp -- short event functions of the window classes

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_stats_arrays.h"
#include "versus_window_terminals.h"
#include "versus_window_dialogs.h"
#include "versus_object_globals.h"

extern "C" {
__declspec(dllimport) HWND __stdcall SetFocus(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseCapture();
__declspec(dllimport) INT __stdcall EndDialog(HWND Dialog, INT Result);
}

// 0x2149d0: WWindow::GetPackageName
const TCHAR *WWindow::GetPackageName()
{
    return L"Window";
}

// 0x215d70: WTerminal::VirtualSlot27
void WTerminal::VirtualSlot27(UBOOL bShow)
{
    Shown = bShow;
}

// 0x215e00: WTerminal::VirtualSlot14: the edit box takes the focus.
void WTerminal::VirtualSlot14(HWND Other)
{
    SetFocus(Display);
}

// 0x216530: WLog::OnDestroy: the log stops being sent to the window.
void WLog::OnDestroy()
{
    GLogHook = 0;
    WWindow::OnDestroy();
}

// 0x216bd0: WDialog::EndDialogTrue
void WDialog::EndDialogTrue()
{
    EndDialog(hWnd, 1);
}

// 0x216ef0: WDragInterceptor::VirtualSlot51: letting go of the button ends the drag.
void WDragInterceptor::VirtualSlot51()
{
    ReleaseCapture();
}
