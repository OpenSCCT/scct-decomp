// versus_property_item_draw.cpp -- the line of one property, on screen
#include "versus_property_items.h"

// FRect::operator+, a unit of versus_rect_add.cpp. The link expands some of the calls here.
inline FRect FRect::operator+(const FRect &R) const
{
    return FRect(Min + R.Min, Max + R.Max);
}

// FAKEMATCH: the original is the plain Cast template. The link calls the copy for float properties
// here and expands others; noinline stands for that choice.
template <> __declspec(noinline) UFloatProperty *Cast<UFloatProperty>(UObject *Object)
{
    return Object && Object->IsA(UFloatProperty::StaticClass()) ? (UFloatProperty *)Object : 0;
}

// FAKEMATCH: the original is FRect::operator+ throughout. The link calls it for the last sum of
// Draw and expands the one before; this copy stands for the called one.
class FCalledRect : public FRect {
public:
    FRect Add(const FRect &R) const;
};

__declspec(noinline) FRect FCalledRect::Add(const FRect &R) const
{
    return FRect(Min + R.Min, Max + R.Max);
}

// FPropertyItem::Draw: the name left of the divider, the value right of it.
void FPropertyItem::Draw(HDC DC)
{
    FRect Rect = GetRect();
    TCHAR Text[4096];

    FillRect(DC, Rect, BrushGrayA0Alternate);

    FRect LeftRect = Rect;
    LeftRect.Max.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, LeftRect + FRect(0, 1 - GetSelected(), -1, 0), GetBackgroundBrush(GetSelected()));
    LeftRect.Min.X += GetIndentPixels(1);
    DrawTreeLines(DC, Rect, 0);
    SetBkMode(DC, TRANSPARENT);
    if (ArrayIndex == -1)
        appStrcpy(Text, *Name);
    else
        appSprintf(Text, L"[%i]", ArrayIndex);
    SetTextColor(DC, GetTextColor(GetSelected()));
    DrawTextExX(DC, Text, appStrlen(Text), LeftRect + FRect(0, 1, 0, 0), DT_WINDOW_TEXT, 0);
    if (GetSelected())
        DrawTextExX(DC, Text, appStrlen(Text), LeftRect + FRect(1, 1, 0, 0), DT_WINDOW_TEXT, 0);

    FRect RightRect = Rect;
    RightRect.Min.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, RightRect + FRect(0, 1, 0, 0), GetBackgroundBrush(0));
    RightRect.Max.X -= ButtonWidth;

    BYTE *Value = GetReadAddress(this);
    SetTextColor(DC, GetTextColor(0));
    if ((Property->ArrayDim != 1 && ArrayIndex == -1) || Cast<UArrayProperty>(Property)) {
        TCHAR *Ellipsis = L"...";
        DrawTextExX(DC, Ellipsis, appStrlen(Ellipsis), RightRect + FRect(4, 0, 0, 1),
            DT_WINDOW_TEXT, 0);
    } else if (Value) {
        if (Cast<UStructProperty>(Property)
            && Cast<UStructProperty>(Property)->Struct->GetFName() == NAME_Color) {
            FillRect(DC, RightRect + FRect(4, 4, -4, -4), BrushBlack);
            DWORD Color = *(DWORD *)Value;
            HBRUSH Brush = CreateSolidBrush(
                ((Color & 0xff) << 16) + ((Color >> 16) & 0xff) + (Color & 0xff00));
            FillRect(DC, RightRect + FRect(5, 5, -5, -5), Brush);
            DeleteObject(Brush);
        } else {
            Text[0] = 0;
            GetPropertyText(Text);
            UProperty *Shown = Property;
            if (Cast<UFloatProperty>(Shown) || Cast<UIntProperty>(Shown)
                || (Cast<UByteProperty>(Shown) && !Cast<UByteProperty>(Shown)->Enum)) {
                if (Equation.Len() == 0)
                    Equation = Text;
                appStrcpy(Text, *Equation);
                DrawTextExX(DC, Text, appStrlen(Text),
                    ((FCalledRect &)RightRect).Add(FRect(4, 1, 0, 0)), DT_WINDOW_TEXT, 0);
            } else {
                DrawTextExX(DC, Text, appStrlen(Text), RightRect + FRect(4, 1, 0, 0),
                    DT_WINDOW_TEXT, 0);
            }
        }
    }
}
