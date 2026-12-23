// versus_window_terminals.h -- the terminal and log windows of the Window package (Versus)
//
// The includer brings FString and TArray. The class names are the texts their GetWindowClassName
// functions give; the names of functions and members are ours.
#ifndef VERSUS_WINDOW_TERMINALS_H
#define VERSUS_WINDOW_TERMINALS_H

#include "versus_window_types.h"
#include "versus_core_exec.h"
#include "versus_core_output_device.h"

class WTerminal;

// The edit box of a terminal: what is typed into it goes to the terminal.
class WEditTerminal : public WEdit {
public:
    WEditTerminal(WTerminal *InOwner, INT InId = 0);
    ~WEditTerminal();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void VirtualSlot22(TCHAR Char);
    virtual void VirtualSlot26();
    virtual void VirtualSlot28();
    virtual void OnRightButtonDown();
    void OpenWindow();
    void SetFont(HGDIOBJ Font);

    WTerminal *OwnerTerminal;
};

class WTerminalBase : public WWindow {
public:
    WTerminalBase(FName InPersistentName, WWindow *InOwnerWindow)
        : WWindow(InPersistentName, InOwnerWindow) {}
    ~WTerminalBase();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void TypeChar(TCHAR Char) = 0;
    virtual void Paste() = 0;
};

// A scrolling text window whose last line takes commands. It is also an output device.
class WTerminal : public WTerminalBase, public FOutputDevice {
public:
    WTerminal(FName InPersistentName, WWindow *InOwnerWindow);
    ~WTerminal();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void VirtualSlot14(HWND Other);
    virtual void VirtualSlot16(DWORD Flags, INT Width, INT Height);
    virtual void VirtualSlot27(UBOOL bShow);
    virtual void VirtualSlot34();
    virtual void TypeChar(TCHAR Char);
    virtual void Paste();
    virtual void Serialize(const TCHAR *Text, EName Event);
    void SelectTyping();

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
    WLog(const TCHAR *InLogFilename, FArchive *&InLogAr, FName InPersistentName,
        WWindow *InOwnerWindow = 0);
    ~WLog();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual void SetText(const TCHAR *Text);
    virtual void VirtualSlot13(HWND Sender, tagCOPYDATASTRUCT *Data);
    virtual void VirtualSlot19(INT Command);
    virtual void VirtualSlot27(UBOOL bShow);
    virtual UBOOL CloseWindow();
    virtual void OnDestroy();
    void OpenWindow(UBOOL bShow, UBOOL bMdi);

    UINT NotifyMessage;
    FArchive *&LogAr;
    FString LogFilename;
};

#endif // VERSUS_WINDOW_TERMINALS_H
