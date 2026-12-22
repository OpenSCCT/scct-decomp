// versus_log_window_messages.cpp -- what the log window does with its messages
#include "versus_property_items.h"

#define WM_NULL 0x0000
#define WM_LBUTTONDOWN 0x0201
#define WM_RBUTTONDOWN 0x0204
#define EM_SCROLLCARET 0x00b7
#define NIM_DELETE 2
#define SW_SHOWNORMAL 1
#define SYSTEM_FIXED_FONT 11
#define WS_TERMINAL_EDIT 0x502008c4   // child, visible, vertical scroll bar; multiline, read only
#define TPM_RIGHTBUTTON 0x0002
#define IDMENU_NotifyIcon 117
// The commands of the icon's menu. The names are ours.
#define ID_NotifyShowLog 40002
#define ID_NotifyExit 40004
#define ID_NotifyExit2 40005
#define ID_NotifyPreferences 40006
#define ID_NotifyPreferences2 40007
#define FILEWRITE_Append 0x08
#define FILEWRITE_AllowRead 0x10

struct NOTIFYICONDATAW;
struct tagCOPYDATASTRUCT {
    DWORD dwData;
    DWORD cbData;
    void *lpData;
};

extern "C" {
__declspec(dllimport) INT __stdcall SetForegroundWindow(HWND Window);
__declspec(dllimport) void __stdcall PostQuitMessage(INT ExitCode);
__declspec(dllimport) HMENU __stdcall GetSubMenu(HMENU Menu, INT Position);
__declspec(dllimport) INT __stdcall TrackPopupMenu(HMENU Menu, UINT Flags, INT X, INT Y,
    INT Reserved, HWND Window, const RECT *Rect);
__declspec(dllimport) INT __stdcall DestroyMenu(HMENU Menu);
}
__declspec(dllimport) HMENU __stdcall LoadMenuX(void *Instance, const TCHAR *Name);
__declspec(dllimport) INT __stdcall PostMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

extern INT (__stdcall *ShellNotifyIconW)(DWORD Message, NOTIFYICONDATAW *Data);
extern NOTIFYICONDATAW NotifyIcon;
extern UBOOL bNotifyIconShown;
extern UBOOL GIsRequestingExit;

UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen, UBOOL UseEscape);
void LocalizeSubMenu(HMENU Menu, const TCHAR *Name, const TCHAR *Package);

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Command, FOutputDevice *Ar) = 0;
};

// A window whose last line takes commands. The names of the members are ours.
class WTerminal : public WWindow, public FOutputDevice {
public:
    WEdit Display;
    INT unk_98;
    FExec *Exec;
    INT MaxLines;
    INT SlackLines;
    TCHAR Typing[256];
    UBOOL Shown;

    virtual void VirtualSlot34();
};

// The log window.
class WLog : public WTerminal {
public:
    UINT NotifyMessage;
    FArchive *&LogAr;
    FString LogFilename;

    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual void VirtualSlot13(HWND Sender, COPYDATASTRUCT *Data);
    virtual void VirtualSlot19(INT Command);
    virtual UBOOL VirtualSlot55();
};

extern WLog *GLogWindow;

// RemoveNotifyIcon: takes the icon out of the notification area. The name is ours.
void __cdecl RemoveNotifyIcon()
{
    if (bNotifyIconShown)
        ShellNotifyIconW(NIM_DELETE, &NotifyIcon);
}

inline void SetFont(WWindow &Window, HANDLE Font)
{
    SendMessageX(Window, WM_SETFONT, (UINT)Font, 0);
}

// WTerminal::VirtualSlot34: opens the edit control that fills the window.
void WTerminal::VirtualSlot34()
{
    Display.OpenWindow(WS_TERMINAL_EDIT);
    SetFont(Display, GetStockObject(SYSTEM_FIXED_FONT));
    Display.SetText(Typing);
}

// WLog::VirtualSlot13: another copy of the program sent its command line.
void WLog::VirtualSlot13(HWND Sender, COPYDATASTRUCT *Data)
{
    if (Exec) {
        Exec->Exec(L"TakeFocus", GLogWindow);
        TCHAR Token[1024];
        if (ParseToken((const TCHAR *&)Data->lpData, Token, 1024, 0) && Token[0] != '-')
            Exec->Exec(*(FString(L"") + L"Open " + Token), GLogWindow);
    }
}

// WLog::VirtualSlot55: the window is only hidden when it is closed.
UBOOL WLog::VirtualSlot55()
{
    Show(0);
    throw L"NoRoute";
}

// WLog::VirtualSlot19: a command of the icon's menu.
void WLog::VirtualSlot19(INT Command)
{
    if (Command == ID_NotifyExit || Command == ID_NotifyExit2) {
        PostQuitMessage(0);
        GIsRequestingExit = 1;
    } else if (Command == ID_NotifyPreferences || Command == ID_NotifyPreferences2) {
        if (Exec)
            Exec->Exec(L"PREFERENCES", GLogWindow);
    } else if (Command == ID_NotifyShowLog) {
        ShowWindow(hWnd, SW_SHOWNORMAL);
        SetForegroundWindow(hWnd);
    }
}

// WLog::WndProc: a click on the icon in the notification area opens its menu.
LONG WLog::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    if (Message == NotifyMessage) {
        if (lParam == WM_RBUTTONDOWN || lParam == WM_LBUTTONDOWN) {
            POINT Location;
            ::GetCursorPos(&Location);
            HMENU Menu = LoadMenuX(hInstanceWindow, (const TCHAR *)IDMENU_NotifyIcon);
            LocalizeSubMenu(Menu, L"IDMENU_NotifyIcon", L"Window");
            SetForegroundWindow(hWnd);
            TrackPopupMenu(GetSubMenu(Menu, 0), lParam == WM_LBUTTONDOWN ? 0 : TPM_RIGHTBUTTON,
                Location.x, Location.y, 0, hWnd, 0);
            DestroyMenu(Menu);
            PostMessageX(hWnd, WM_NULL, 0, 0);
        }
        return 1;
    }
    return WWindow::WndProc(Message, wParam, lParam);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LogWindowMessages(WLog *Window, COPYDATASTRUCT *Data, const TCHAR **Streams, TCHAR *Token)
{
    Escape(&GMalloc);
    Window->WLog::VirtualSlot13(0, Data);
    Window->WTerminal::VirtualSlot34();
    ParseToken(Streams[0], Token, 100, 0);
    ParseToken(Streams[1], Token + 100, 200, 1);
}
