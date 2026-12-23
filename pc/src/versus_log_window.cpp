// versus_log_window.cpp -- the log window and its icon in the notification area
#include "versus_property_items.h"
#include "versus_core_globals.h"
#include "versus_object_globals.h"
#include "versus_window_globals.h"

#define WS_EX_MDICHILD 0x0040
#define WS_LOG_WINDOW 0x00cc0000    // caption, system menu, sizing border
#define WS_LOG_CHILD 0x46cf0000     // the same, clipped, with both size boxes, in its parent
#define NIM_ADD 0
#define NIM_MODIFY 1
#define NIF_MESSAGE 1
#define NIF_ICON 2
#define NIF_TIP 4
#define IDICON_MAINFRAME ((const TCHAR *)128)

struct NOTIFYICONDATAW {
    DWORD cbSize;
    HWND hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    HANDLE hIcon;
    TCHAR szTip[128];
    DWORD dwState;
    DWORD dwStateMask;
    TCHAR szInfo[256];
    UINT uTimeout;
    TCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
};
struct NOTIFYICONDATAA;

__declspec(dllimport) HANDLE __stdcall LoadIconX(void *Instance, const TCHAR *Name);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src,
    unsigned int Count);
extern "C" __declspec(dllimport) ANSICHAR *__cdecl strncpy(ANSICHAR *Dest, const ANSICHAR *Src,
    unsigned int Count);
extern "C" int __cdecl atexit(void (__cdecl *Function)());
extern "C" INT __stdcall Shell_NotifyIconA(DWORD Message, NOTIFYICONDATAA *Data);
extern INT (__stdcall *ShellNotifyIconW)(DWORD Message, NOTIFYICONDATAW *Data);

inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}

// The icon in the notification area, whether it is there, and what takes it away at the end. The
// names are ours.
extern NOTIFYICONDATAW NotifyIcon;
extern ANSICHAR NotifyIconTipAnsi[64];
void __cdecl RemoveNotifyIcon();

// A window whose last line takes commands. The names of the members are ours.
class WTerminal : public WWindow, public FOutputDevice {
public:
    WEdit Display;
    INT unk_98[4];
    TCHAR Typing[256];
    UBOOL Shown;
};

// The log window.
class WLog : public WTerminal {
public:
    UINT NotifyMessage;

    virtual void SetText(const TCHAR *Text);
    void OpenWindow(UBOOL bShow, UBOOL bMdi);
};

// WLog::SetText: the notification icon's tip follows the window's title.
void WLog::SetText(const TCHAR *Text)
{
    WWindow::SetText(Text);
    if (bNotifyIconShown) {
        if (GUnicodeOS)
            appStrncpy(NotifyIcon.szTip, Text, 128);
        else
            strncpy(NotifyIconTipAnsi, TCHAR_TO_ANSI(Text), 64);
        ShellNotifyIconW(NIM_MODIFY, &NotifyIcon);
    }
}

// FAKEMATCH: MdiChild ? WS_EX_MDICHILD : 0, written out in the call. The compiler then folds the
// test of the one-bit member into a shift, which the executable does not.
inline DWORD SelectStyle(UBOOL bTest, DWORD Set, DWORD Clear)
{
    return bTest ? Set : Clear;
}

// WLog::OpenWindow: opens the window, makes it the log's hook, and gives a server its icon.
__declspec(noinline) void WLog::OpenWindow(UBOOL bShow, UBOOL bMdi)
{
    MdiChild = bMdi;
    PerformCreateWindowEx(SelectStyle(MdiChild, WS_EX_MDICHILD, 0), L"Unreal Log Window",
        MdiChild ? WS_LOG_CHILD : WS_LOG_WINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 512, 256,
        OwnerWindow ? OwnerWindow->hWnd : 0, 0, (HINSTANCE)hInstance);
    Show(bShow);
    UpdateWindow(*this);
    GLogHook = this;
    if (!GIsClient) {
        NotifyIcon.cbSize = sizeof(NotifyIcon);
        NotifyIcon.hWnd = hWnd;
        NotifyIcon.uID = 0;
        NotifyIcon.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
        NotifyIcon.uCallbackMessage = NotifyMessage;
        NotifyIcon.hIcon = LoadIconX(hInstanceWindow, IDICON_MAINFRAME);
        NotifyIcon.szTip[0] = 0;
        ShellNotifyIconW(NIM_ADD, &NotifyIcon);
        bNotifyIconShown = 1;
        atexit(RemoveNotifyIcon);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LogWindow(WLog **Windows, const TCHAR *Text)
{
    Windows[0]->OpenWindow(1, 0);
    Windows[1]->OpenWindow(0, 1);
    Windows[0]->WLog::SetText(Text);
}
