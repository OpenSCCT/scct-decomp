// versus_property_item_color_dialog.cpp -- the colour dialog of a colour in a property window
#include "versus_property_items.h"
#include "versus_app_memzero.h"

typedef DWORD COLORREF;

struct tagCHOOSECOLORW {
    DWORD lStructSize;
    HWND hwndOwner;
    HWND hInstance;
    COLORREF rgbResult;
    COLORREF *lpCustColors;
    DWORD Flags;
    LONG lCustData;
    void *lpfnHook;
    const TCHAR *lpTemplateName;
};

#define CC_RGBINIT 0x0001
#define CC_FULLOPEN 0x0002
#define RGB(r, g, b) \
    ((COLORREF)(((BYTE)(r) | ((_WORD)((BYTE)(g)) << 8)) | (((DWORD)(BYTE)(b)) << 16)))
#define GetRValue(rgb) ((BYTE)(rgb))
#define GetGValue(rgb) ((BYTE)(((_WORD)(rgb)) >> 8))
#define GetBValue(rgb) ((BYTE)((rgb) >> 16))

extern "C" __declspec(dllimport) INT __stdcall ChooseColorW(tagCHOOSECOLORW *Choose);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

extern COLORREF CustomColors[16];

struct FColor {
    BYTE B, G, R, A;
};

// FPropertyItem::OnChooseColor: the colour dialog opens on the property's colour, and its
// choice becomes the property's value.
void FPropertyItem::OnChooseColor()
{
    DWORD *Address = (DWORD *)GetReadAddress(this, 0);
    DWORD OldColor = Address ? *Address : 0;
    tagCHOOSECOLORW Choose;
    appMemzero(&Choose, sizeof(Choose));
    Choose.lStructSize = sizeof(Choose);
    Choose.hwndOwner = OwnerProperties->List;
    Choose.lpCustColors = CustomColors;
    Choose.rgbResult = RGB(((FColor *)&OldColor)->R, ((FColor *)&OldColor)->G,
        ((FColor *)&OldColor)->B);
    Choose.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (ChooseColorW(&Choose) == 1) {
        TCHAR Text[256];
        appSprintf(Text, L"(R=%i,G=%i,B=%i)", GetRValue(Choose.rgbResult),
            GetGValue(Choose.rgbResult), GetBValue(Choose.rgbResult));
        SetValue(Text);
        InvalidateRect(OwnerProperties->List, 0, 0);
        UpdateWindow(OwnerProperties->List);
    }
    Collapse();
    Redraw();
}
