// versus_window_edit_list.cpp -- edit control members the linker gave register arguments
//
// Class and method names are ours, taken from the message each method sends.
#include "versus_window_message_dispatch.h"

#define EM_SCROLLCARET 0x00b7
#define EM_REPLACESEL 0x00c2

class WEdit : public WControl {
public:
    void ScrollCaret();
    void ReplaceSelection(const TCHAR *Text);
};

// WEdit::ScrollCaret: brings the caret into view.
void WEdit::ScrollCaret()
{
    SendMessageX(hWnd, EM_SCROLLCARET, 0, 0);
}

// WEdit::ReplaceSelection: replaces the selected text; the change can be undone.
void WEdit::ReplaceSelection(const TCHAR *Text)
{
    TCHAR_CALL_OS(SendMessageX(hWnd, EM_REPLACESEL, 1, (LONG)Text),
        SendMessageX(hWnd, EM_REPLACESEL, 1, (LONG)TCHAR_TO_ANSI(Text)));
}

// Scaffolding for the link, not part of the unit.
void Driver_EditList(WEdit *Edit, const TCHAR *Text)
{
    Edit->ScrollCaret();
    Edit->ReplaceSelection(Text);
    Edit->ReplaceSelection(Text + 1);
    Edit->ScrollCaret();
}
