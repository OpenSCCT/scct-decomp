// terminal.cpp -- the terminal window: an edit box whose last line takes commands
//
// The names of the functions are those of Versus.
#include "terminal.h"
#include "../core/app_text.h"
#include "../core/clipboard.h"

#define KEY_COPY 3
#define KEY_BACKSPACE 8
#define KEY_PASTE 22
#define KEY_ESCAPE 27
#define KEY_DELETE 127
#define WS_EX_MDICHILD 0x00000040
#define WS_EX_APPWINDOW 0x00040000
#define WS_LOG_WINDOW 0x00cc0000    // caption, system menu, sizing border
#define WS_LOG_CHILD 0x46cf0000     // the same, clipped, with both size boxes, in its parent
#define CW_USEDEFAULT ((INT)0x80000000)
#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

WINDOW_FUNCTIONS(WTerminalBase)

WINDOW_FUNCTIONS(WEditTerminal)

// WEditTerminal::OnChar: passes a typed character on, except the one that copies.
void WEditTerminal::OnChar(TCHAR Char)
{
    if (Char != KEY_COPY) {
        OwnerTerminal->TypeChar(Char);
        throw NO_ROUTE;
    }
}

// WEditTerminal::OnRightButtonDown: keeps the edit box's own menu closed.
void WEditTerminal::OnRightButtonDown()
{
    throw NO_ROUTE;
}

// WEditTerminal::OnPaste: the terminal pastes for the edit box.
void WEditTerminal::OnPaste()
{
    OwnerTerminal->Paste();
    throw NO_ROUTE;
}

// WEditTerminal::OnUndo: nothing in a terminal can be undone.
void WEditTerminal::OnUndo()
{
    throw NO_ROUTE;
}

WINDOW_FUNCTIONS(WTerminal)

// WTerminal::OnShowWindow
void WTerminal::OnShowWindow(UBOOL bShow)
{
    Shown = bShow;
}

// WTerminal::OnCreate: opens the edit box when the window is created.
inline void WTerminal::OnCreate()
{
    Display.OpenWindow(1, 1, 1, 0, 0);
    Display.SetFont((HFONT)GetStockObject(DEFAULT_GUI_FONT));
    Display.SetText(Typing);
}

// WTerminal::OnSetFocus: the edit box has the focus for the window.
void WTerminal::OnSetFocus(HWND Other)
{
    SetFocus(Display);
}

// WTerminal::OnSize: the edit box fills the window.
void WTerminal::OnSize(DWORD Flags, INT Width, INT Height)
{
    Display.MoveWindow(FRect(0, 0, Width, Height), 1);
    Display.ScrollCaret();
}

// WTerminal::Serialize: adds a line above the one being typed and drops the oldest lines.
inline void WTerminal::Serialize(const TCHAR *Text, EName Event)
{
    if (Event == NAME_Title) {
        SetText(Text);
        return;
    }
    if (Shown) {
        Display.SetRedraw(0);
        INT LineCount = Display.GetLineCount();
        if (LineCount > MaxLines) {
            INT NewLineCount = Max(LineCount - SlackLines, 0);
            INT Index = Display.GetLineIndex(LineCount - NewLineCount);
            Display.SetSelection(0, Index);
            Display.ReplaceSelection(L"");
            INT Length = Display.GetLength();
            Display.SetSelection(Length, Length);
            Display.ScrollCaret();
        }
        TCHAR Line[1024] = L"";
        appStrncat(Line, *FName(Event), ARRAY_COUNT(Line));
        appStrncat(Line, L": ", ARRAY_COUNT(Line));
        appStrncat(Line, Text, ARRAY_COUNT(Line));
        appStrncat(Line, L"\r\n", ARRAY_COUNT(Line));
        appStrncat(Line, Typing, ARRAY_COUNT(Line));
        Line[ARRAY_COUNT(Line) - 1] = 0;
        SelectTyping();
        Display.SetRedraw(1);
        Display.ReplaceSelection(Line);
    }
}

// WTerminal::SelectTyping: selects what has been typed since the last line.
inline void WTerminal::SelectTyping()
{
    INT Length = Display.GetLength();
    Display.SetSelection(Max(Length - appStrlen(Typing), 0), Length);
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
            Log(LocalizeError("Exec", L"Core", 0));
        SelectTyping();
    } else if ((Char == KEY_BACKSPACE || Char == KEY_DELETE) && Length > 1) {
        Typing[Length - 1] = 0;
    } else if (Char == KEY_ESCAPE) {
        appStrcpy(Typing, L">");
    }
    Display.ReplaceSelection(Typing);
    if (Char == KEY_PASTE)
        Paste();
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

// WTerminal::WTerminal: an empty terminal of 256 lines that shows a prompt.
WTerminal::WTerminal(FName InPersistentName, WWindow *InOwnerWindow)
    : WTerminalBase(InPersistentName, InOwnerWindow), Display(this), Exec(0), MaxLines(256),
      SlackLines(64), Shown(0)
{
    appStrcpy(Typing, L">");
}

// WTerminal::OpenWindow
void WTerminal::OpenWindow(UBOOL bMdi, UBOOL bInTaskBar)
{
    MdiChild = bMdi;
    PerformCreateWindowEx(MdiChild ? WS_EX_MDICHILD : bInTaskBar ? WS_EX_APPWINDOW : 0,
        *FString::Printf(LocalizeGeneral("LogWindow", L"Window", 0), LocalizeGeneral("Product", L"Core", 0)),
        MdiChild ? WS_LOG_CHILD : WS_LOG_WINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 512, 256,
        OwnerWindow ? OwnerWindow->hWnd : 0, 0, hInstance);
}
