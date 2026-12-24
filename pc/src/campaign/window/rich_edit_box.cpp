// rich_edit_box.cpp -- what the program sends to an edit box for formatted texts and what the box answers
//
// The messages identify the functions. Their names are invented.
#include <string.h>
#include "window.h"
#include "../core/feedback_context.h"

#define EM_SETREADONLY 0x00cf
#define EM_EXLIMITTEXT 0x0435
#define EM_STREAMIN 0x0449
#define EM_STREAMOUT 0x044a
#define EN_CHANGE 0x0300
#define ES_MULTILINE 0x0004
#define ES_NOHIDESEL 0x0100
#define ES_READONLY 0x0800
#define ES_SUNKEN 0x4000
#define ES_SAVESEL 0x8000
#define WS_HSCROLL 0x00100000
#define SF_TEXT 1
#define SF_RTF 2
// Texts longer than this show a message while they move.
#define SLOW_TEXT_SIZE 25000

typedef DWORD (__stdcall *EDITSTREAMCALLBACK)(DWORD, BYTE *, LONG, LONG *);

struct EDITSTREAM {
    DWORD dwCookie;
    DWORD dwError;
    EDITSTREAMCALLBACK pfnCallback;
};

// The text that moves, for the two functions the window calls.
extern INT GStreamSize;             // 0x113175f4
extern ANSICHAR *GStreamText;       // 0x113175f8
extern INT GStreamPosition;         // 0x113175fc

// ReadStream: gives the window the next part of the text.
static DWORD __stdcall ReadStream(DWORD Cookie, BYTE *Buffer, LONG Count, LONG *Done)
{
    if (GStreamSize - GStreamPosition < Count) {
        strncpy((ANSICHAR *)Buffer, GStreamText, GStreamSize - GStreamPosition);
        *Done = GStreamSize - GStreamPosition;
    } else {
        strncpy((ANSICHAR *)Buffer, GStreamText, Count);
        GStreamText += Count;
        *Done = Count;
    }
    return 0;
}

// WriteStream: takes a part of the text from the window.
static DWORD __stdcall WriteStream(DWORD Cookie, BYTE *Buffer, LONG Count, LONG *Done)
{
    strncat(GStreamText, (ANSICHAR *)Buffer, Count);
    *Done = Count;
    return 0;
}

// WRichEdit::Load: shows a text.
void WRichEdit::Load(ANSICHAR *Text, INT Size)
{
    if (Size > SLOW_TEXT_SIZE)
        GWarn->BeginSlowTask(L"Loading text...", 1);
    GStreamText = Text;
    GStreamSize = Size;
    GStreamPosition = 0;
    EDITSTREAM Stream;
    Stream.dwCookie = 0;
    Stream.dwError = 0;
    Stream.pfnCallback = ReadStream;
    SendMessageX(*this, EM_STREAMIN, SF_RTF, (LPARAM)&Stream);
    if (Size > SLOW_TEXT_SIZE)
        GWarn->EndSlowTask();
}

// WRichEdit::Save: copies the text out of the window.
void WRichEdit::Save(ANSICHAR *Text, INT Size)
{
    if (Size > SLOW_TEXT_SIZE)
        GWarn->BeginSlowTask(L"Saving text...", 1);
    GStreamText = Text;
    GStreamSize = Size;
    GStreamPosition = 0;
    EDITSTREAM Stream;
    Stream.dwCookie = 0;
    Stream.dwError = 0;
    Stream.pfnCallback = WriteStream;
    SendMessageX(*this, EM_STREAMOUT, SF_TEXT, (LPARAM)&Stream);
    if (Size > SLOW_TEXT_SIZE)
        GWarn->EndSlowTask();
}

// WRichEdit::InterceptControlCommand: calls the delegate after the text changed.
UBOOL WRichEdit::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
{
    if (HIWORD(wParam) == EN_CHANGE) {
        ChangeDelegate();
        return 1;
    }
    return 0;
}

// WRichEdit::SetLimit: the longest text the window takes.
void WRichEdit::SetLimit(INT Limit)
{
    SendMessageX(*this, EM_EXLIMITTEXT, Limit, 0);
}

// WRichEdit::SetReadOnly
void WRichEdit::SetReadOnly(UBOOL bReadOnly)
{
    SendMessageX(*this, EM_SETREADONLY, bReadOnly, 0);
}

// WRichEdit::OpenWindow
void WRichEdit::OpenWindow(UBOOL bVisible, UBOOL bReadOnly)
{
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | WS_VSCROLL | WS_HSCROLL | ES_SAVESEL | ES_SUNKEN
        | ES_NOHIDESEL | ES_MULTILINE | (bVisible ? WS_VISIBLE : 0) | (bReadOnly ? ES_READONLY : 0),
        0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}
