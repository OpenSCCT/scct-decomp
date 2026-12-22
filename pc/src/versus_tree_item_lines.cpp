// versus_tree_item_lines.cpp -- the lines that tie the items of a property window together
#include "versus_property_items.h"

#define HEADER_HEIGHT 20

// FAKEMATCH: the original is GetDepth, 0x217290. The link calls it once in DrawTreeLines and expands
// it once, so this copy has its body.
inline INT ItemDepth(FTreeItem *Item)
{
    INT Depth = 0;
    for (FTreeItem *P = Item->Parent; P != Item->OwnerProperties->GetRoot(); P = P->Parent)
        Depth++;
    return Depth;
}

// FTreeItem::DrawTreeLines: the lines from the items above, and the box that opens the item.
void FTreeItem::DrawTreeLines(HDC DC, FRect Rect, UBOOL bTop)
{
    SetBkMode(DC, TRANSPARENT);
    SetTextColor(DC, 0);
    if (OwnerProperties->ShowTreeLines) {
        FTreeItem *Item = this;
        for (INT i = GetDepth(); i >= 0; i--) {
            UBOOL bHeader = Item->GetHeight() == HEADER_HEIGHT;
            UBOOL bAbove = !((Item->Parent->Children.Last() == Item
                && Item->Parent->Children.Last() != this)
                || (i == 0 && Item->Parent->Children(0) == this));
            UBOOL bBelow = Item->Parent->Children.Last() != Item;
            FPoint Corner(Rect.Min.X + i * (OwnerProperties->ShowTreeLines ? 12 : 8), Rect.Min.Y);
            if (!bHeader) {
                if (bAbove || bBelow)
                    FillRect(DC, FRect(Corner + FPoint(8, bAbove ? 0 : 8),
                        Corner + FPoint(9, bBelow ? GetHeight() : 8)), BrushGray40);
                if (i == ItemDepth(this))
                    FillRect(DC, FRect(Corner + FPoint(8, 8), Corner + FPoint(20, 9)),
                        BrushGray40);
            }
            Item = Item->Parent;
        }
    }
    if (Expandable) {
        FRect Box = GetExpanderRect() + GetRect().Min;
        if (!bTop) {
            FillRect(DC, Box, BrushGray40);
            Box = Box.Inner(FPoint(1, 1));
            FillRect(DC, Box, GetBackgroundBrush(0));
            Box = Box.Inner(FPoint(1, 1));
        }
        INT X = Box.Min.X + Box.Width() / 2;
        INT Y = Box.Min.Y + Box.Height() / 2;
        FillRect(DC, FRect(Box.Min.X, Y, Box.Max.X, Y + 1), BrushGray40);
        if (!Expanded)
            FillRect(DC, FRect(X, Box.Min.Y, X + 1, Box.Max.Y), BrushGray40);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_DrawTreeLines(FTreeItem *Item, HDC DC, FRect *Rect)
{
    Item->FTreeItem::DrawTreeLines(DC, *Rect, 0);
}
