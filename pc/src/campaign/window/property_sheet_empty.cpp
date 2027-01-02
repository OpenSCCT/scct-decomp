// property_sheet_empty.cpp -- WPropertySheet: takes away all tabs
#include "window.h"
#include "window_resources.h"

#define TCM_DELETEALLITEMS 0x1309

// WTabControl::Empty, which the sheet expands. The function of its own stands in property_sheet.cpp.
inline void WTabControl::Empty()
{
    SendMessageX(*this, TCM_DELETEALLITEMS, 0, 0);
}

// WPropertySheet::Empty: takes away all tabs and keeps the pages
void WPropertySheet::Empty()
{
    Tabs->Empty();
}
