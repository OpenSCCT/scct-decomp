// versus_property_window_layout.cpp -- the size of the list in a property window
#include "versus_property_items.h"

#define GWL_STYLE (-16)
#define LB_GETITEMHEIGHT 0x01a1

extern "C" {
__declspec(dllimport) LONG __stdcall GetWindowLongW(HWND Window, INT Index);
__declspec(dllimport) INT __stdcall AdjustWindowRect(RECT *Rect, DWORD Style, INT Menu);
}

// WProperties::ResizeList: the list is as high as its lines, or as the window allows.
void WProperties::ResizeList()
{
    FRect Client = GetClientRect();
    FRect Rect(0, 0, 0, 4);
    for (INT i = List.GetCount() - 1; i >= 0; i--)
        Rect.Max.Y += SendMessageX(List, LB_GETITEMHEIGHT, i, 0);
    AdjustWindowRect(Rect, GetWindowLongW(List, GWL_STYLE), 0);
    if (unk_fc) {
        List.MoveWindow(FRect(0, 0, Client.Width(), Min(Client.Height() - 27, Rect.Height())), 1);
        unk_100->MoveWindow(FRect(Client.Width() - 158, Client.Height() - 27, Client.Width() - 4,
            Client.Height() - 4), 1);
    } else {
        List.MoveWindow(FRect(0, 0, Client.Width(), Min(Client.Height(), Rect.Height())), 1);
    }
}
