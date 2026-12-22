// versus_windows_viewport_key_map.cpp -- tells the number pad's keys from the cursor keys
#include "versus_windows_viewport.h"

// The number pad without Num Lock sends the cursor keys' codes, without the extended key bit.
class UNumberPadViewport : public UWindowsViewport {
public:
    INT GetNumberPadKey(INT Key, LONG lParam);
};

// GetNumberPadKey: the number pad key behind a cursor key's code.
INT UNumberPadViewport::GetNumberPadKey(INT Key, LONG lParam)
{
    if (!(lParam & 0x1000000)) {
        if (Key == 0x21)
            return 0x69;
        if (Key == 0x22)
            return 0x63;
        if (Key == 0x23)
            return 0x61;
        if (Key == 0x24)
            return 0x67;
        if (Key == 0x25)
            return 0x64;
        if (Key == 0x26)
            return 0x68;
        if (Key == 0x27)
            return 0x66;
        if (Key == 0x28)
            return 0x62;
        if (Key == 0x2d)
            return 0x60;
        if (Key == 0x2e)
            return 0x6e;
    }
    return Key;
}

// Scaffolding for the link, not part of the unit.
INT Driver_KeyMap(UNumberPadViewport *Viewport, INT A, LONG B)
{
    return Viewport->GetNumberPadKey(A, B) + Viewport->GetNumberPadKey(A + 1, B + 1);
}
