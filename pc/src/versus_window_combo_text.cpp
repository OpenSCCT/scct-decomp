// versus_window_combo_text.cpp -- members of the Window package's combo box
//
// Class and method names are ours, taken from the message each method sends.
#include "versus_window_objects.h"

#define appAlloca(size) ((size == 0) ? 0 : _alloca((size + 7) & ~7))

#define CB_ERR (-1)
#define CB_GETLBTEXT 0x0148
#define CB_GETLBTEXTLEN 0x0149

extern const TCHAR NoEntryText[];       // L"", retail keeps this copy for this use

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

// WComboBox::GetString: the text of one entry, empty when there is no such entry.
FString WComboBox::GetString(INT Index)
{
    INT Length = SendMessageX(*this, CB_GETLBTEXTLEN, Index, 0);
    if (Length == CB_ERR)
        return FString(NoEntryText);
    TCHAR *Text = (TCHAR *)appAlloca((Length + 1) * sizeof(TCHAR));
    SendMessageX(*this, CB_GETLBTEXT, Index, (LONG)Text);
    return FString(Text);
}

