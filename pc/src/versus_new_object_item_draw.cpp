// versus_new_object_item_draw.cpp -- the line that offers a new object, on screen
#include "versus_property_items.h"

// FRect::operator+, a unit of versus_rect_add.cpp. The compiler expands it here.
inline FRect FRect::operator+(const FRect &R) const
{
    return FRect(Min + R.Min, Max + R.Max);
}

// FNewObjectItem::Draw: the word "New" left of the divider, the class chosen right of it.
void FNewObjectItem::Draw(HDC DC)
{
    FRect Rect = GetRect();
    TCHAR Text[4096];

    FillRect(DC, Rect, BrushGrayA0Alternate);

    FRect LeftRect = Rect;
    LeftRect.Max.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, LeftRect + FRect(0, 1 - GetSelected(), -1, 0),
        GetBackgroundBrush(GetSelected()));
    LeftRect.Min.X += GetIndentPixels(1);
    DrawTreeLines(DC, Rect, 0);
    SetBkMode(DC, TRANSPARENT);
    appStrcpy(Text, L"New");
    SetTextColor(DC, GetTextColor(GetSelected()));
    DrawTextExX(DC, Text, appStrlen(Text), LeftRect + FRect(0, 1, 0, 0),
        DT_WINDOW_TEXT, 0);

    FRect RightRect = Rect;
    RightRect.Min.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, RightRect + FRect(0, 1, 0, 0), GetBackgroundBrush(0));
    RightRect.Max.X -= ButtonWidth;
    SetTextColor(DC, GetTextColor(0));
    DrawTextExX(DC, (TCHAR *)*ClassName, ClassName.Len(),
        RightRect + FRect(4, 1, 0, 0), DT_WINDOW_TEXT, 0);
}
