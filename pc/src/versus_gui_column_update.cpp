// versus_gui_column_update.cpp -- the sort text of one changed item of a column list
#include "versus_gui_script_layout.h"

TCHAR *IntToString(INT Value);

// Stores the text a column list sorts an item by. The name is invented: retail expands it here,
// taking the address of the element before it passes the text.
inline void SetSortString(FMultiColumnSortData &Data, const FString &Text)
{
    Data.SortString = Text;
}

// UGUIMultiColumnList::execUpdatedItem
void UGUIMultiColumnList::execUpdatedItem(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Item);
    P_FINISH;

    if (Item >= 0 && Item < InvSortData.Num()) {
        INT SortIndex = InvSortData(Item);
        const TCHAR *Suffix = IntToString(Item);
        if (SortIndex >= 0 && SortIndex < SortData.Num())
            SetSortString(SortData(SortIndex), eventGetSortString(Item) + Suffix);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(Native);

void Driver_ColumnUpdate()
{
    Escape((Native)&UGUIMultiColumnList::execUpdatedItem);
}
