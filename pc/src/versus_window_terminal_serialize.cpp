// versus_window_terminal_serialize.cpp -- how a terminal window shows the lines of a log
#include "versus_window_objects.h"

#define WM_SETREDRAW 0x000b
#define EM_SETSEL 0x00b1
#define EM_SCROLLCARET 0x00b7
#define EM_GETLINECOUNT 0x00ba
#define EM_LINEINDEX 0x00bb

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
};

class WEdit : public WControl {
public:
    BYTE unk_40[0x20];

    void ReplaceSelection(const TCHAR *Text);
};

class WTerminal : public WWindow, public FOutputDevice {
public:
    WEdit Display;
    INT MaxLines, SlackLines;
    TCHAR Typing[256];
    UBOOL Shown;

    virtual void Serialize(const TCHAR *Text, EName Event);
    void SelectTyping();
};

inline INT Max(INT A, INT B)
{
    return A >= B ? A : B;
}

// appStrncat: appends as much of Source as MaxLen characters allow.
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

// Retail keeps each use of these texts in its own writable copy.
extern TCHAR EmptySelection[];          // L""
extern TCHAR NameSeparator[];           // L": "
extern TCHAR LineEnd[];                 // L"\r\n"

// WTerminal::Serialize: adds a line above the one being typed and drops the oldest lines.
void WTerminal::Serialize(const TCHAR *Text, EName Event)
{
    if (Event == NAME_Title) {
        SetText(Text);
        return;
    }
    if (Shown) {
        SendMessageX(Display, WM_SETREDRAW, 0, 0);
        INT LineCount = SendMessageX(Display, EM_GETLINECOUNT, 0, 0);
        if (LineCount > MaxLines) {
            INT NewLineCount = Max(LineCount - SlackLines, 0);
            INT Index = SendMessageX(Display, EM_LINEINDEX, LineCount - NewLineCount, 0);
            SendMessageX(Display, EM_SETSEL, 0, Index);
            Display.ReplaceSelection(EmptySelection);
            INT Length = Display.GetLength();
            SendMessageX(Display, EM_SETSEL, Length, Length);
            SendMessageX(Display, EM_SCROLLCARET, 0, 0);
        }
        TCHAR Line[1024] = L"";
        appStrncat(Line, *FName(Event), 1024);
        appStrncat(Line, NameSeparator, 1024);
        appStrncat(Line, Text, 1024);
        appStrncat(Line, LineEnd, 1024);
        appStrncat(Line, Typing, 1024);
        Line[1023] = 0;
        SelectTyping();
        SendMessageX(Display, WM_SETREDRAW, 1, 0);
        Display.ReplaceSelection(Line);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_TerminalSerialize(WTerminal *Terminal, const TCHAR *Text)
{
    Terminal->SelectTyping();
    Terminal->WTerminal::Serialize(Text, NAME_None);
}

// The abstract class brings _purecall into the link as its last symbol. The recorder names the
// unnamed empty text that Line starts from by its distance from that symbol.
void Escape(void *);
struct FDriverAbstract {
    FDriverAbstract() { Escape(this); }
    virtual void Pure() = 0;
};
struct FDriverConcrete : public FDriverAbstract {
    virtual void Pure();
};
void Driver_Abstract()
{
    FDriverConcrete Object;
    Escape(&Object);
}
