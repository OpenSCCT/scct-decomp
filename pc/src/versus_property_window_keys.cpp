// versus_property_window_keys.cpp -- the focus and the keys of a property window
#include "versus_property_items.h"

#define WM_KEYDOWN 0x0100
#define VK_TAB 0x09
#define VK_SHIFT 0x10
#define VK_UP 0x26
#define VK_DOWN 0x28
#define COLOR_BTNFACE 15

struct tagPAINTSTRUCT {
    HDC hdc;
    INT fErase;
    RECT rcPaint;
    INT fRestore;
    INT fIncUpdate;
    BYTE rgbReserved[32];
};
typedef tagPAINTSTRUCT PAINTSTRUCT;

extern "C" {
__declspec(dllimport) short __stdcall GetKeyState(INT Key);
__declspec(dllimport) INT __stdcall PostMessageW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
__declspec(dllimport) INT __stdcall GetUpdateRect(HWND Window, RECT *Rect, INT Erase);
__declspec(dllimport) HDC __stdcall BeginPaint(HWND Window, PAINTSTRUCT *Paint);
__declspec(dllimport) INT __stdcall EndPaint(HWND Window, const PAINTSTRUCT *Paint);
}

// WPropertiesBase::VirtualSlot21, for WM_ACTIVATE: gives the current line its controls while the
// window is active.
void WPropertiesBase::VirtualSlot21(UBOOL bActive)
{
    if (bActive == 1) {
        SetFocus(List);
        if (!FocusItem)
            SetItemFocus(1);
    } else {
        SetItemFocus(0);
    }
}

// WPropertiesBase::VirtualSlot33, for WM_PAINT: fills what the list leaves uncovered.
void WPropertiesBase::VirtualSlot33()
{
    if (GetUpdateRect(*this, 0, 0)) {
        PAINTSTRUCT Paint;
        HDC DC = BeginPaint(*this, &Paint);
        FRect Rect = GetClientRect();
        Rect.Min.Y = List.GetClientRect().Max.Y;
        FillRect(DC, Rect, (HBRUSH)(COLOR_BTNFACE + 1));
        EndPaint(*this, &Paint);
    }
}

// WPropertiesBase::SnoopChar: keys go to the item in focus.
void WPropertiesBase::SnoopChar(WWindow *Window, INT Char)
{
    if (FocusItem)
        FocusItem->SnoopChar(Window, Char);
}

// WPropertiesBase::SnoopKeyDown: Tab moves through the list.
void WPropertiesBase::SnoopKeyDown(WWindow *Window, INT Key)
{
    if (Key == VK_TAB)
        PostMessageW(List, WM_KEYDOWN, (GetKeyState(VK_SHIFT) & 0x8000) ? VK_UP : VK_DOWN, 0);
}

// WPropertiesBase::SetValue: gives the item in focus a value.
void WPropertiesBase::SetValue(const TCHAR *Value)
{
    if (FocusItem)
        FocusItem->SetValue(Value);
}

// WPropertiesBase::VirtualSlot64
void WPropertiesBase::VirtualSlot64()
{
    if (NotifyHook)
        NotifyHook->NotifyExec(this, L"USE_PROPERTIES_SET");
}
