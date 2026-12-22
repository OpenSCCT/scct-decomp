// versus_header_item.cpp -- the items that head a group of properties
#include "versus_property_items.h"

extern TCHAR LocalizeDefaultLanguage[];

// FTreeItem::GetDepth, a unit of its own. The link expands it here.
inline INT FTreeItem::GetDepth()
{
    INT Depth = 0;
    for (FTreeItem *Item = Parent; Item != OwnerProperties->GetRoot(); Item = Item->Parent)
        Depth++;
    return Depth;
}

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
    if (appStricmp(LocalizeDefaultLanguage, L"jpt") == 0)
        TextOutX(DC, Rect.Min.X, Rect.Min.Y, *Caption, Caption.Len());
    else
        DrawTextExX(DC, (TCHAR *)*Caption, Caption.Len(), Rect, DT_WINDOW_TEXT, 0);
}

// FHeaderItem::OnItemSetFocus: a light's color can be chosen in a dialog or picked on screen.
void FHeaderItem::OnItemSetFocus()
{
    if (GetCaption() == L"LightColor") {
        AddButton(L"Color", FDelegate(this, (TDelegate)&FHeaderItem::OnChooseColor));
        AddButton(L"Pick", FDelegate(this, (TDelegate)&FHeaderItem::OnPickColor));
    }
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

// FTreeItem::OnPickColor
void FTreeItem::OnPickColor()
{
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, L"USECOLOR");
    Redraw();
}

// Scaffolding for the link, not part of the unit.
void Driver_19ba0(FHeaderItem **Items, HDC *DCs, INT *Depths)
{
    Items[0]->FHeaderItem::Draw(DCs[0]);
    Items[1]->FHeaderItem::Draw(DCs[1]);
    Depths[0] = Items[0]->GetDepth();
    Depths[1] = Items[1]->GetDepth();
}
