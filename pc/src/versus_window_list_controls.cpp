// versus_window_list_controls.cpp -- members of the Window package's combo box
//
// Class and method names are ours, taken from the message each method sends.
#include "versus_window_message_dispatch.h"

#define CB_ERR (-1)
#define CB_ADDSTRING 0x0143
#define CB_GETLBTEXT 0x0148
#define CB_GETLBTEXTLEN 0x0149
#define CB_FINDSTRING 0x014c
#define CB_SETCURSEL 0x014e
#define CB_FINDSTRINGEXACT 0x0158

// The combo box; its own virtual functions follow WWindow's 57.
class WComboBox : public WControl {
public:
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void AddString(const TCHAR *Text);
    virtual FString GetString(INT Index);
    virtual void VirtualSlot61();
    virtual void SetCurrent(const TCHAR *Text);
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual INT FindString(const TCHAR *Text);
    virtual INT FindStringExact(const TCHAR *Text);
};

// WComboBox::AddString: appends one entry.
void WComboBox::AddString(const TCHAR *Text)
{
    TCHAR_CALL_OS(SendMessageX(hWnd, CB_ADDSTRING, 0, (LONG)Text),
        SendMessageX(hWnd, CB_ADDSTRING, 0, (LONG)TCHAR_TO_ANSI(Text)));
}

// WComboBox::SetCurrent: selects the entry that starts with the text.
void WComboBox::SetCurrent(const TCHAR *Text)
{
    INT Index = FindString(Text);
    SendMessageX(hWnd, CB_SETCURSEL, Index, 0);
}

// WComboBox::FindString: the first entry that starts with the text, or -1.
INT WComboBox::FindString(const TCHAR *Text)
{
    INT Index = TCHAR_CALL_OS(SendMessageX(hWnd, CB_FINDSTRING, -1, (LONG)Text),
        SendMessageX(hWnd, CB_FINDSTRING, -1, (LONG)TCHAR_TO_ANSI(Text)));
    return Index != CB_ERR ? Index : -1;
}

// WComboBox::FindStringExact: the entry equal to the text, or -1.
INT WComboBox::FindStringExact(const TCHAR *Text)
{
    INT Index = TCHAR_CALL_OS(SendMessageX(hWnd, CB_FINDSTRINGEXACT, -1, (LONG)Text),
        SendMessageX(hWnd, CB_FINDSTRINGEXACT, -1, (LONG)TCHAR_TO_ANSI(Text)));
    return Index != CB_ERR ? Index : -1;
}
