// header_item.cpp -- the lines that head a group of others, and the colour of a light that such a line shows
//
// The names of the functions are those of Versus. FHeaderItem is also an allocation tag of the executable.
#include "tree_item.h"
#include "color_values.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/notify_hook.h"
#include "../object/field_iterator.h"

#define STATE_Editable 0x01     // UState::StateFlags

#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))

// FHeaderItem::Draw: a frame, a bar inside it, the tree lines and the caption.
void FHeaderItem::Draw(HDC DC)
{
    FRect Rect = GetRect();
    UBOOL bTop = GetDepth() == 0;

    FillRect(DC, Rect, GetBackgroundBrush(0));
    INT Left = 1 + GetIndentPixels(0);
    Rect = FRect(Rect.Min + FPoint(Left, 1), Rect.Max - FPoint(1, 1));
    FillRect(DC, Rect, bTop ? BrushBlack : BrushGrayA0Alternate);
    Rect = FRect(Rect.Min + FPoint(1, 1), Rect.Max - FPoint(1, 1));
    FillRect(DC, Rect, bTop ? BrushGrayB4 : BrushGray80);
    Rect = FRect(Rect.Min + FPoint(1, 1), Rect.Max - FPoint(1, 1));

    DrawTreeLines(DC, GetRect(), bTop);
    SetTextColor(DC, GetTextColor(GetSelected()));
    SetBkMode(DC, TRANSPARENT);

    FString Caption = GetCaption();
    Rect = FRect(Rect.Min + FPoint(18, 0), Rect.Max - FPoint(18, 0));
    if (appStricmp(UObject::GetLanguage(), L"jpt") == 0)
        TextOutW(DC, Rect.Min.X, Rect.Min.Y, *Caption, Caption.Len());
    else
        DrawTextExX(DC, (TCHAR *)*Caption, Caption.Len(), Rect, DT_WINDOW_TEXT, 0);
}

// FTreeItem::RGBToHSV: the hue, saturation and brightness of a colour, each from 0 to 255. A saturation of 255
// stands for white.
FVector FTreeItem::RGBToHSV(FVector Color)
{
    FVector Result;
    FLOAT Smallest = min(Color.X, min(Color.Y, Color.Z));
    FLOAT Largest = max(Color.X, max(Color.Y, Color.Z));
    FLOAT Range = Largest - Smallest;
    Result.Y = 255.f - Range / Largest * 255.f;
    Result.Z = Largest;
    if (Result.Y == 255.f) {
        Result.X = 0.f;
    } else {
        FLOAT Hue;
        FLOAT Inverse = 1.f / Range;
        FLOAT Red = (Largest - Color.X) * Inverse;
        FLOAT Green = (Largest - Color.Y) * Inverse;
        FLOAT Blue = (Largest - Color.Z) * Inverse;
        if (Color.X == Largest) {
            if (Color.Y == Smallest)
                Hue = 5.f + Blue;
            else
                Hue = 1.f - Green;
        } else if (Color.Y == Largest) {
            if (Color.Z == Smallest)
                Hue = 1.f + Red;
            else
                Hue = 3.f - Blue;
        } else {
            if (Color.X == Smallest)
                Hue = 3.f + Green;
            else
                Hue = 5.f - Red;
        }
        if (Hue >= 6.f)
            Hue = 0.f;
        Result.X = 256.f * (Hue / 6.f);
    }
    return Result;
}

// FHeaderItem::OnItemSetFocus: a light's color can be chosen in a dialog or picked on screen.
void FHeaderItem::OnItemSetFocus()
{
    if (GetCaption() == L"LightColor") {
        AddButton(LocalizeGeneral("ColorButton", GPackage, 0), FDelegate(this, (TDelegate)&FHeaderItem::OnChooseColor));
        AddButton(LocalizeGeneral("PickButton", GPackage, 0), FDelegate(this, (TDelegate)&FHeaderItem::OnPickColor));
    }
}

// FTreeItem::OnChooseColor: the colour dialog opens on the light's colour and its choice goes to
// the item's children.
void FTreeItem::OnChooseColor()
{
    static DWORD CustomColors[16];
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
    check(Children.Num());
    FVector Color = HSVToRGB(Hue, Saturation, Brightness);
    CHOOSECOLORA Choose;
    appMemzero(&Choose, sizeof(Choose));
    Choose.lStructSize = sizeof(Choose);
    Choose.hwndOwner = OwnerProperties->List;
    Choose.lpCustColors = CustomColors;
    Choose.rgbResult = RGB(Color.X, Color.Y, Color.Z);
    Choose.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (ChooseColorA(&Choose) == 1) {
        FVector HSV = RGBToHSV(FVector(GetRValue(Choose.rgbResult), GetGValue(Choose.rgbResult),
            GetBValue(Choose.rgbResult)));
        check(Children.Num());
        for (INT i = 0; i < Children.Num(); i++) {
            FTreeItem *Child = Children(i);
            if (Child->GetCaption() == L"LightHue")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.X));
            if (Child->GetCaption() == L"LightSaturation")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.Y));
            if (Child->GetCaption() == L"LightBrightness")
                Child->SetValue(*FString::Printf(L"%d", (INT)HSV.Z));
        }
        InvalidateRect(OwnerProperties->List, 0, 0);
        UpdateWindow(OwnerProperties->List);
    }
    Redraw();
}

// FPropertyItemBase::GetStates: the names of the states of the objects' class marked for the editor. The
// classes of this window lie with all their code in headers of the original, so the method is inline here too.
inline void FPropertyItemBase::GetStates(TArray<FName> &Names)
{
    if (BaseClass)
        for (TFieldIterator<UState> It(BaseClass); It; ++It)
            if (It->StateFlags & STATE_Editable)
                Names.AddUniqueItem(It->GetFName());
}

// FPropertyItemBase::GetCaption
FString FPropertyItemBase::GetCaption()
{
    return Caption;
}

// FHeaderItem::FHeaderItem
FHeaderItem::FHeaderItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable)
    : FTreeItem(InOwnerProperties, InParent, InExpandable)
{
}

// FPropertyItemBase::FPropertyItemBase
FPropertyItemBase::FPropertyItemBase(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, DWORD InFlagMask,
    const TCHAR *InCaption)
    : FHeaderItem(InOwnerProperties, InParent), Caption(InCaption), FlagMask(InFlagMask), BaseClass(0)
{
}

// FHeaderItem::OnItemKillFocus
void FHeaderItem::OnItemKillFocus(UBOOL bAbort)
{
    for (INT i = 0; i < Buttons.Num(); i++)
        delete Buttons(i);
    Buttons.Empty();
    ButtonWidth = 0;
    Redraw();
}
