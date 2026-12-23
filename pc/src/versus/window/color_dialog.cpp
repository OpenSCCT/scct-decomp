// color_dialog.cpp -- setting a light's colour in a property window
#include "../math/light_color.h"
#include "../core/array_destroy.h"
#include "../core/app_memzero.h"
#include "window_globals.h"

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

// FTreeItem::SetValue: a colour given to a light's colour item becomes the hue, saturation and
// brightness of its children.
void FTreeItem::SetValue(const TCHAR *Value)
{
    if (GetCaption() == L"LightColor") {
        FString Text(Value);
        INT Position = Text.InStr(L"R=");
        INT Red = Position != -1 ? appAtoi(*Text.Mid(Position + 2)) : 255;
        Position = Text.InStr(L"G=");
        INT Green = Position != -1 ? appAtoi(*Text.Mid(Position + 2)) : 255;
        Position = Text.InStr(L"B=");
        INT Blue = Position != -1 ? appAtoi(*Text.Mid(Position + 2)) : 255;
        FVector HSV = RGBToHSV(FVector(Red, Green, Blue));
        for (INT i = 0; i < Children.Num(); i++) {
            FTreeItem *Child = Children(i);
            if (Child->GetCaption() == L"LightHue")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.X));
            if (Child->GetCaption() == L"LightSaturation")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.Z));
            if (Child->GetCaption() == L"LightBrightness")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.Y));
        }
        Redraw();
    }
}

// FTreeItem::OnChooseColor: the colour dialog opens on the light's colour and its choice goes to
// the item's children. The original gives LightSaturation the lightness (Z) that RGBToHSV returns
// and LightBrightness the saturation (Y).
void FTreeItem::OnChooseColor()
{
    Collapse();
    Expand();
    BYTE Hue = 0, Saturation = 0, Brightness = 0;
    for (INT j = 0; j < Children.Num(); j++) {
        FPropertyItem *Child = static_cast<FPropertyItem *>(Children(j));
        TCHAR Text[256];
        if (Child->GetCaption() == L"LightHue") {
            Child->GetPropertyText(Text);
            Hue = appAtoi(Text);
        }
        if (Child->GetCaption() == L"LightSaturation") {
            Child->GetPropertyText(Text);
            Saturation = appAtoi(Text);
        }
        if (Child->GetCaption() == L"LightBrightness") {
            Child->GetPropertyText(Text);
            Brightness = appAtoi(Text);
        }
    }
    FVector Color = HSVToRGB(Hue, Saturation, Brightness);
    tagCHOOSECOLORW Choose;
    appMemzero(&Choose, sizeof(Choose));
    Choose.lStructSize = sizeof(Choose);
    Choose.hwndOwner = OwnerProperties->List;
    Choose.lpCustColors = CustomColors;
    Choose.rgbResult = RGB(Color.X, Color.Y, Color.Z);
    Choose.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (ChooseColorW(&Choose) == 1) {
        FVector HSV = RGBToHSV(FVector(GetRValue(Choose.rgbResult), GetGValue(Choose.rgbResult),
            GetBValue(Choose.rgbResult)));
        for (INT i = 0; i < Children.Num(); i++) {
            FTreeItem *Child = Children(i);
            if (Child->GetCaption() == L"LightHue")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.X));
            if (Child->GetCaption() == L"LightSaturation")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.Z));
            if (Child->GetCaption() == L"LightBrightness")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.Y));
        }
        InvalidateRect(OwnerProperties->List, 0, 0);
        UpdateWindow(OwnerProperties->List);
    }
    Redraw();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_SetValue(FTreeItem *Item, const TCHAR *Value)
{
    Escape(&GMalloc);
    Item->FTreeItem::SetValue(Value);
}

void Driver_ChooseColor(FTreeItem *Item)
{
    Escape(&GMalloc);
    Item->AddButton(L"Color", FDelegate(Item, (TDelegate)&FTreeItem::OnChooseColor));
}
