// versus_window_terminal_commands.cpp -- the command line of a terminal window
//
// The names of the members are ours, taken from what the functions do.
#include "versus_window_control_events.h"

typedef HANDLE HGDIOBJ;
#define WM_SETFONT 0x0030
#define EM_SETSEL 0x00b1
#define EM_SCROLLCARET 0x00b7
#define DEFAULT_GUI_FONT 17
#define WS_EX_CLIENTEDGE 0x0200
#define TERMINAL_STYLE 0x502008c4
#define KEY_PASTE 22
#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

extern "C" {
__declspec(dllimport) HGDIOBJ __stdcall GetStockObject(INT Object);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Source, unsigned int Count);
}
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Source) { return wcscpy(Dest, Source); }
inline INT Max(INT A, INT B) { return A >= B ? A : B; }
FString appClipboardPaste();
extern void *hInstance;

// Appends as much of Source as MaxLen characters allow.
inline void appStrncat(TCHAR *Dest, const TCHAR *Source, INT MaxLen)
{
    INT Length = appStrlen(Dest);
    TCHAR *End = Dest + Length;
    MaxLen -= Length;
    if (MaxLen > 0) {
        wcsncpy(End, Source, MaxLen);
        End[MaxLen - 1] = 0;
    }
}

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
    void Log(const TCHAR *Text);
};
extern FOutputDevice *GLog;

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Command, FOutputDevice &Ar);
};

class WTerminal;

// The edit box of a terminal: what is typed into it goes to the terminal.
class WEditTerminal : public WEdit {
public:
    virtual void VirtualSlot22(TCHAR Char);
    virtual void VirtualSlot26();
    virtual void VirtualSlot28();
    virtual void OnRightButtonDown();

    // Makes a visible, scrolled, read-only edit box of many lines, to be sized later.
    void OpenWindow()
    {
        PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, TERMINAL_STYLE, 0, 0, 0, 0, *OwnerWindow,
            (HMENU)ControlId, (HINSTANCE)hInstance);
        SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
    }
    void SetFont(HGDIOBJ Font) { SendMessageX(*this, WM_SETFONT, (UINT)Font, 0); }

    WTerminal *OwnerTerminal;
};

class WTerminal : public WWindow, public FOutputDevice {
public:
    virtual void VirtualSlot16(DWORD Flags, INT Width, INT Height);
    virtual void VirtualSlot34();
    virtual void TypeChar(TCHAR Char);
    virtual void Paste();

    WEditTerminal Display;
    FExec *Exec;
    INT MaxLines, SlackLines;
    TCHAR Typing[256];
    UBOOL Shown;

    void SelectTyping();
};

// WTerminal::SelectTyping: selects what has been typed since the last line.
void WTerminal::SelectTyping()
{
    INT Length = Display.GetLength();
    SendMessageX(Display, EM_SETSEL, Max(Length - appStrlen(Typing), 0), Length);
}

// WEditTerminal::VirtualSlot22: passes a typed character on, except the one that copies.
void WEditTerminal::VirtualSlot22(TCHAR Char)
{
    if (Char != 3) {
        OwnerTerminal->TypeChar(Char);
        throw (TCHAR *)L"NoRoute";
    }
}

// WEditTerminal::OnRightButtonDown: keeps the edit box's own menu closed.
void WEditTerminal::OnRightButtonDown()
{
    throw (TCHAR *)L"NoRoute";
}

// WEditTerminal::VirtualSlot26: the terminal pastes for the edit box.
void WEditTerminal::VirtualSlot26()
{
    OwnerTerminal->Paste();
    throw (TCHAR *)L"NoRoute";
}

// WEditTerminal::VirtualSlot28: nothing in a terminal can be undone.
void WEditTerminal::VirtualSlot28()
{
    throw (TCHAR *)L"NoRoute";
}

// WTerminal::VirtualSlot34: makes the edit box when the window is created.
void WTerminal::VirtualSlot34()
{
    Display.OpenWindow();
    Display.SetFont(GetStockObject(DEFAULT_GUI_FONT));
    Display.SetText(Typing);
}

// WTerminal::VirtualSlot16: the edit box fills the window.
void WTerminal::VirtualSlot16(DWORD Flags, INT Width, INT Height)
{
    ::MoveWindow(Display, 0, 0, Width, Height, 1);
    SendMessageX(Display, EM_SCROLLCARET, 0, 0);
}

// WTerminal::Paste: adds the clipboard's text to the line being typed.
void WTerminal::Paste()
{
    SelectTyping();
    FString Text = appClipboardPaste();
    appStrncat(Typing, *Text, ARRAY_COUNT(Typing));
    Typing[ARRAY_COUNT(Typing) - 1] = 0;
    for (INT i = 0; Typing[i]; i++)
        if (Typing[i] < 32 || Typing[i] >= 127)
            Typing[i] = 0;
    Display.ReplaceSelection(Typing);
}

// WTerminal::TypeChar: edits the line being typed and runs it when it ends.
void WTerminal::TypeChar(TCHAR Char)
{
    SelectTyping();
    INT Length = appStrlen(Typing);
    if (Char >= 32) {
        if (Length < ARRAY_COUNT(Typing) - 1) {
            Typing[Length] = Char;
            Typing[Length + 1] = 0;
        }
    } else if (Char == '\r' && Length > 1) {
        Display.ReplaceSelection(Typing);
        Display.ReplaceSelection(L"\r\n>");
        TCHAR Command[256];
        appStrcpy(Command, Typing + 1);
        appStrcpy(Typing, L">");
        if (Exec && !Exec->Exec(Command, *GLog))
            Log(L"Unrecognized command");
        SelectTyping();
    } else if ((Char == 8 || Char == 127) && Length > 1) {
        Typing[Length - 1] = 0;
    } else if (Char == 27) {
        appStrcpy(Typing, L">");
    }
    Display.ReplaceSelection(Typing);
    if (Char == KEY_PASTE)
        Paste();
}
