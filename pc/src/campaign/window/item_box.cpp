// item_box.cpp -- WItemBox: a list whose entries draw themselves
#include "tree_item.h"

#define ODS_SELECTED 0x0001

// WItemBox::DrawItem: tells the item whether it is selected and lets it draw
void WItemBox::DrawItem(DRAWITEMSTRUCT *Info)
{
    if (Info->itemData) {
        ((FTreeItemBase *)Info->itemData)->SetSelected(Info->itemState & ODS_SELECTED);
        ((FTreeItemBase *)Info->itemData)->Draw(Info->hDC);
    }
}

// WItemBox::MeasureItem: asks the item for its height
void WItemBox::MeasureItem(MEASUREITEMSTRUCT *Info)
{
    if (Info->itemData)
        Info->itemHeight = ((FTreeItemBase *)Info->itemData)->GetHeight();
}
