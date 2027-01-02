// log_window.cpp -- the log window and its icon in the notification area
//
// The names of the functions are those of Versus.
#include "terminal.h"
#include "../core/app_text.h"
#include "../core/file_manager.h"
#include "../engine/editor_globals.h"

#define WM_NULL 0x0000
#define WM_LBUTTONDOWN 0x0201
#define WM_RBUTTONDOWN 0x0204
#define NIM_ADD 0
#define NIM_MODIFY 1
#define NIM_DELETE 2
#define NIF_MESSAGE 1
#define NIF_ICON 2
#define NIF_TIP 4
#define SW_SHOWNORMAL 1
#define TPM_RIGHTBUTTON 0x0002
#define IDMENU_NotifyIcon 117
// The commands of the icon's menu. The names are invented.
#define ID_NotifyShowLog 40002
#define ID_NotifyExit 40004
#define ID_NotifyExit2 40005
#define ID_NotifyPreferences 40006
#define ID_NotifyPreferences2 40007
#define FILEWRITE_Append 0x08
#define FILEWRITE_AllowRead 0x10
#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

void appRequestExit(UBOOL Force);                                               // 0x3d0df0
void LocalizeSubMenu(HMENU Menu, const TCHAR *Name, const TCHAR *Package);      // 0x11800
extern "C" int __cdecl atexit(void (__cdecl *Function)());

// RemoveNotifyIcon: takes the icon out of the notification area. The name is invented.
void __cdecl RemoveNotifyIcon()
{
    if (bNotifyIconShown) {
        if (GUnicodeOS)
            ShellNotifyIcon(NIM_DELETE, &NotifyIcon);
        else
            Shell_NotifyIconA(NIM_DELETE, &NotifyIconAnsi);
    }
}

WINDOW_FUNCTIONS(WLog)

// WLog::OnCreate: the text of the log has letters of one width.
void WLog::OnCreate()
{
    Display.OpenWindow(1, 1, 1, 0, 0);
    Display.SetFont((HFONT)GetStockObject(ANSI_FIXED_FONT));
    Display.SetText(Typing);
}

// WLog::OnClose: the window is only hidden when it is closed.
UBOOL WLog::OnClose()
{
    Show(0);
    throw NO_ROUTE;
}

// WLog::OnCommand: a command of the icon's menu.
void WLog::OnCommand(INT Command)
{
    if (Command == ID_NotifyExit || Command == ID_NotifyExit2) {
        appRequestExit(0);
    } else if (Command == ID_NotifyPreferences || Command == ID_NotifyPreferences2) {
        if (Exec)
            Exec->Exec(L"PREFERENCES", *GLogWindow);
    } else if (Command == ID_NotifyShowLog) {
        ShowWindow(hWnd, SW_SHOWNORMAL);
        SetForegroundWindow(hWnd);
    }
}

// WLog::SetText: the notification icon's tip follows the window's title.
void WLog::SetText(const TCHAR *Text)
{
    WWindow::SetText(Text);
    if (bNotifyIconShown) {
        if (GUnicode && !GUnicodeOS) {
            appMemcpy(NotifyIconAnsi.szTip, TCHAR_TO_ANSI(Text),
                Min<INT>(ARRAY_COUNT(NotifyIconAnsi.szTip), appStrlen(Text) + 1));
            NotifyIconAnsi.szTip[ARRAY_COUNT(NotifyIconAnsi.szTip) - 1] = 0;
            Shell_NotifyIconA(NIM_MODIFY, &NotifyIconAnsi);
        } else {
            appStrncpy(NotifyIcon.szTip, Text, ARRAY_COUNT(NotifyIcon.szTip));
            ShellNotifyIcon(NIM_MODIFY, &NotifyIcon);
        }
    }
}

// WLog::WndProc: a click on the icon in the notification area opens its menu.
LONG WLog::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    if (Message == NotifyMessage) {
        if (lParam == WM_RBUTTONDOWN || lParam == WM_LBUTTONDOWN) {
            POINT Location;
            ::GetCursorPos(&Location);
            HMENU Menu = LoadMenuX(hInstanceWindow, MAKEINTRESOURCE(IDMENU_NotifyIcon));
            LocalizeSubMenu(Menu, L"IDMENU_NotifyIcon", L"Window");
            SetForegroundWindow(hWnd);
            TrackPopupMenu(GetSubMenu(Menu, 0), lParam == WM_LBUTTONDOWN ? 0 : TPM_RIGHTBUTTON,
                Location.x, Location.y, 0, hWnd, 0);
            PostMessageX(hWnd, WM_NULL, 0, 0);
        }
        return 1;
    }
    return WWindow::WndProc(Message, wParam, lParam);
}

// WLog::OpenWindow: opens the window, makes it the log's hook, and gives a server its icon.
void WLog::OpenWindow(UBOOL bShow, UBOOL bMdi)
{
    WTerminal::OpenWindow(bMdi, 0);
    Show(bShow);
    UpdateWindow(*this);
    GLogHook = this;
    if (!GIsClient && !GIsEditor) {
        NotifyIcon.cbSize = sizeof(NotifyIcon);
        NotifyIcon.hWnd = hWnd;
        NotifyIcon.uID = 0;
        NotifyIcon.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
        NotifyIcon.uCallbackMessage = NotifyMessage;
        NotifyIcon.hIcon = LoadIconX(hInstanceWindow, WINDOW_ICON);
        NotifyIcon.szTip[0] = 0;
        if (GUnicode && !GUnicodeOS) {
            NotifyIconAnsi.cbSize = sizeof(NotifyIconAnsi);
            NotifyIconAnsi.hWnd = hWnd;
            NotifyIconAnsi.uID = 0;
            NotifyIconAnsi.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
            NotifyIconAnsi.uCallbackMessage = NotifyMessage;
            NotifyIconAnsi.hIcon = LoadIconA(hInstanceWindow, (LPCSTR)WINDOW_ICON);
            NotifyIconAnsi.szTip[0] = 0;
            Shell_NotifyIconA(NIM_ADD, &NotifyIconAnsi);
        } else {
            ShellNotifyIcon(NIM_ADD, &NotifyIcon);
        }
        bNotifyIconShown = 1;
        atexit(RemoveNotifyIcon);
    }
}

// WLog::OnDestroy
void WLog::OnDestroy()
{
    GLogHook = 0;
    WWindow::OnDestroy();
}

// WLog::WLog: the log window. Its icon reports back through a message of its own.
WLog::WLog(const TCHAR *InLogFilename, FArchive *&InLogAr, FName InPersistentName, WWindow *InOwnerWindow)
    : WTerminal(InPersistentName, InOwnerWindow), NotifyMessage(RegisterWindowMessageX(L"UnrealNidMessage")),
      LogAr(InLogAr), LogFilename(InLogFilename)
{
}

// WLog::OnCopyData: another copy of the program sent its command line.
void WLog::OnCopyData(HWND Sender, COPYDATASTRUCT *Data)
{
    if (Exec) {
        Exec->Exec(L"TakeFocus", *GLogWindow);
        TCHAR Token[1024];
        if (ParseToken((const TCHAR *&)Data->lpData, Token, ARRAY_COUNT(Token), 0) && Token[0] != '-')
            Exec->Exec(*(FString(L"") + L"Open " + Token), *GLogWindow);
    }
}
