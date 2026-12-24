// edit_box.cpp -- what the program sends to an edit box or a track bar and what they answer
//
// The messages identify the functions. Their names are invented.
#include "window.h"

#define EM_GETLINECOUNT 0x00ba
#define EM_LINEINDEX 0x00bb
#define EM_SETREADONLY 0x00cf
#define EN_CHANGE 0x0300
#define ES_MULTILINE 0x0004
#define ES_AUTOVSCROLL 0x0040
#define ES_AUTOHSCROLL 0x0080
#define ES_NOHIDESEL 0x0100
#define ES_READONLY 0x0800
#define WS_HSCROLL 0x00100000
#define GWL_STYLE (-16)

// WEdit::InterceptControlCommand: calls the delegate after the text changed.
UBOOL WEdit::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
{
    if (HIWORD(wParam) == EN_CHANGE) {
        ChangeDelegate();
        return 1;
    }
    return 0;
}

// WEdit::GetReadOnly
UBOOL WEdit::GetReadOnly()
{
    return (WINDOW_CALL(GetWindowLongW(*this, GWL_STYLE), GetWindowLongA(*this, GWL_STYLE)) & ES_READONLY) != 0;
}

// WEdit::SetReadOnly
void WEdit::SetReadOnly(UBOOL bReadOnly)
{
    SendMessageX(*this, EM_SETREADONLY, bReadOnly, 0);
}

// WEdit::GetLineCount
INT WEdit::GetLineCount()
{
    return SendMessageX(*this, EM_GETLINECOUNT, 0, 0);
}

// WEdit::GetLineIndex: the place in the text where a line starts.
INT WEdit::GetLineIndex(INT Line)
{
    return SendMessageX(*this, EM_LINEINDEX, Line, 0);
}

// WEdit::GetSelection
void WEdit::GetSelection(INT &First, INT &Last)
{
    SendMessageX(*this, EM_GETSEL, (WPARAM)&First, (LPARAM)&Last);
}

// WEdit::SetSelection
void WEdit::SetSelection(INT First, INT Last)
{
    SendMessageX(*this, EM_SETSEL, First, Last);
}

// WEdit::ReplaceSelection: puts a text in place of the selected one. The user can undo it.
void WEdit::ReplaceSelection(const TCHAR *Text)
{
    SendMessageTextX(*this, EM_REPLACESEL, 1, Text);
}

// WEdit::GetModify: whether the user changed the text.
UBOOL WEdit::GetModify()
{
    return SendMessageX(*this, EM_GETMODIFY, 0, 0) != 0;
}

// WEdit::SetModify
void WEdit::SetModify(UBOOL bModified)
{
    SendMessageX(*this, EM_SETMODIFY, bModified, 0);
}

// WEdit::ScrollCaret: scrolls the caret into view.
void WEdit::ScrollCaret()
{
    SendMessageX(*this, EM_SCROLLCARET, 0, 0);
}

// WEdit::OpenWindow
void WEdit::OpenWindow(UBOOL bVisible, UBOOL bMultiline, UBOOL bReadOnly, UBOOL bScroll, UBOOL bKeepSelection)
{
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | ES_AUTOHSCROLL | ES_AUTOVSCROLL
        | (bVisible ? WS_VISIBLE : 0) | (bReadOnly ? ES_READONLY : 0) | (bKeepSelection ? ES_NOHIDESEL : 0)
        | (bMultiline ? ES_MULTILINE | WS_VSCROLL : 0) | (bScroll ? WS_HSCROLL : 0),
        0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}
