// terminal.h -- the terminal and log windows
//
// The class names are texts of the executable. The slots are those of the tables 0x110b8ab8, 0x110b8bc0, 0x110b8ce0
// and 0x110b8e30. The other names are those of Versus.
#ifndef CAMPAIGN_WINDOW_TERMINAL_H
#define CAMPAIGN_WINDOW_TERMINAL_H

#include "window.h"
#include "window_resources.h"
#include "../core/output_device.h"
#include "../object/subsystem.h"

// A window that hears what is typed into its edit box.
class WTerminalBase : public WWindow {
public:
    WTerminalBase(FName InPersistentName, WWindow *InOwnerWindow) : WWindow(InPersistentName, InOwnerWindow) {}
    ~WTerminalBase();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void TypeChar(TCHAR Char) = 0;
    virtual void Paste() = 0;
};

// The edit box of a terminal: what is typed into it goes to the terminal.
class WEditTerminal : public WEdit {
public:
    WEditTerminal(WTerminalBase *InOwner) : WEdit(InOwner), OwnerTerminal(InOwner) {}
    ~WEditTerminal();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnChar(TCHAR Char);
    virtual void OnPaste();
    virtual void OnUndo();
    virtual void OnRightButtonDown();

    WTerminalBase *OwnerTerminal;

    static WNDPROC SuperProc;                                       // 0x11317004
};

// A scrolling text whose last line takes commands. It is also an output device.
class WTerminal : public WTerminalBase, public FOutputDevice {
public:
    WTerminal(FName InPersistentName, WWindow *InOwnerWindow);
    ~WTerminal();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnSetFocus(HWND Other);
    virtual void OnSize(DWORD Flags, INT Width, INT Height);
    virtual void OnShowWindow(UBOOL bShow);
    virtual void OnCreate();
    virtual void TypeChar(TCHAR Char);
    virtual void Paste();
    virtual void Serialize(const TCHAR *Text, EName Event);
    void SelectTyping();
    void OpenWindow(UBOOL bMdi, UBOOL bInTaskBar);

    WEditTerminal Display;
    FExec *Exec;
    INT MaxLines;
    INT SlackLines;
    TCHAR Typing[256];
    UBOOL Shown;
};

// The log window: a terminal with an icon in the notification area.
class WLog : public WTerminal {
public:
    WLog(const TCHAR *InLogFilename, FArchive *&InLogAr, FName InPersistentName, WWindow *InOwnerWindow);
    ~WLog();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual void SetText(const TCHAR *Text);
    virtual void OnCopyData(HWND Sender, tagCOPYDATASTRUCT *Data);
    virtual void OnCommand(INT Command);
    virtual void OnShowWindow(UBOOL bShow);
    virtual void OnCreate();
    virtual UBOOL OnClose();
    virtual void OnDestroy();
    void OpenWindow(UBOOL bShow, UBOOL bMdi);

    UINT NotifyMessage;
    FArchive *&LogAr;
    FString LogFilename;
};

extern FOutputDevice *GLogHook;     // 0x11230564
extern WLog *GLogWindow;            // 0x11317064

#endif // CAMPAIGN_WINDOW_TERMINAL_H
