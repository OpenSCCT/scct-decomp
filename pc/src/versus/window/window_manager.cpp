// window_manager.cpp -- UWindowManager, and the names under which the window classes are
// registered
//
// Every window class builds its Windows class name from the package that holds it and its own
// name, as window/registration.cpp does when it registers the classes.
#include "../build.h"
#include "../../unreal_types.h"
#include "../engine/stats_arrays.h"
#include "property_window.h"
#include "terminal.h"
#include "dialog.h"
#include "window.h"
#include "../input/input_globals.h"
#include "message_dispatch.h"
#include "../core/core_globals.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
#define WM_NCCREATE 0x0081
#define DWL_MSGRESULT 0
#define GWL_EXSTYLE (-20)
#define WS_EX_MDICHILD 0x0040
#define BROADCAST_QUERY_DENY 1

struct tagCREATESTRUCTW {
    void *lpCreateParams;
};

typedef tagCREATESTRUCTW CREATESTRUCTW;

// What a multiple document client passes on when it makes a child window.
struct tagMDICREATESTRUCTW {
    BYTE unk_0[0x20];
    LONG lParam;
};

typedef tagMDICREATESTRUCTW MDICREATESTRUCTW;

extern "C" {
__declspec(dllimport) UINT __stdcall RegisterWindowMessageW(const TCHAR *Name);
__declspec(dllimport) LONG __stdcall GetWindowLongW(HWND Window, INT Index);
__declspec(dllimport) LONG __stdcall SetWindowLongW(HWND Window, INT Index, LONG Value);
__declspec(dllimport) LONG __stdcall DefWindowProcW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
}

// WLabel::GetWindowClassName
void WLabel::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WLabel");
}

// WButton::GetWindowClassName
void WButton::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WButton");
}

// WCoolButton::GetWindowClassName
void WCoolButton::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WCoolButton");
}

// WEdit::GetWindowClassName
void WEdit::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WEdit");
}

// WTerminalBase::GetWindowClassName
void WTerminalBase::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WTerminalBase");
}

// WEditTerminal::GetWindowClassName
void WEditTerminal::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WEditTerminal");
}

// WTerminal::GetWindowClassName
void WTerminal::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WTerminal");
}

// WLog::GetWindowClassName
void WLog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WLog");
}

// WCrashBoxDialog::GetWindowClassName
void WCrashBoxDialog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WCrashBoxDialog");
}

// WListBox::GetWindowClassName
void WListBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WListBox");
}

// WItemBox::GetWindowClassName
void WItemBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WItemBox");
}

// WProperties::GetWindowClassName
void WProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WProperties");
}

// WObjectProperties::GetWindowClassName
void WObjectProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WObjectProperties");
}

// WConfigProperties::GetWindowClassName
void WConfigProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WConfigProperties");
}

// WWizardPage::GetWindowClassName
void WWizardPage::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WWizardPage");
}

// WWizardDialog::GetWindowClassName
void WWizardDialog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WWizardDialog");
}

// WConfigWizard::GetWindowClassName
void WConfigWizard::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WConfigWizard");
}

// WConfigPageSafeOptions::GetWindowClassName
void WConfigPageSafeOptions::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WConfigPageSafeOptions");
}

// WConfigPageSafeMode::GetWindowClassName
void WConfigPageSafeMode::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WConfigPageSafeMode");
}

// WWindow::StaticProc: finds the window object of a handle and gives it the message. A new window
// is known by the object its creation names.
LRESULT __stdcall WWindow::StaticProc(HWND Window, UINT Message, WPARAM wParam, LPARAM lParam)
{
    INT i;
    for (i = 0; i < GWindows.Num(); i++)
        if (GWindows(i)->hWnd == Window)
            break;

    static UINT AutoPlayMessage = RegisterWindowMessageW(L"QueryCancelAutoPlay");
    if (Message == AutoPlayMessage) {
        SetWindowLongW(Window, DWL_MSGRESULT, 1);
        return 1;
    }

    if (i == GWindows.Num()
        && (Message == WM_NCCREATE || Message == WM_INITDIALOG)) {
        WWindow *Created;
        if (Message == WM_INITDIALOG)
            Created = (WWindow *)lParam;
        else if (GetWindowLongW(Window, GWL_EXSTYLE) & WS_EX_MDICHILD)
            Created = (WWindow *)((MDICREATESTRUCTW *)((CREATESTRUCTW *)lParam)->lpCreateParams)
                          ->lParam;
        else
            Created = (WWindow *)((CREATESTRUCTW *)lParam)->lpCreateParams;
        Created->hWnd = Window;
        for (i = 0; i < GWindows.Num(); i++)
            if (GWindows(i) == Created)
                break;
    }

    if (i == GWindows.Num() || GIsCriticalError)
        return DefWindowProcW(Window, Message, wParam, lParam);
    else
        return GWindows(i)->WndProc(Message, wParam, lParam);
}

// WDragInterceptor::GetWindowClassName
void WDragInterceptor::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WDragInterceptor");
}

// WComboBox::GetWindowClassName
void WComboBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WComboBox");
}

// WTrackBar::GetWindowClassName
void WTrackBar::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WTrackBar");
}
