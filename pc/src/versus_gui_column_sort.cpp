// versus_gui_column_sort.cpp -- the sort order of a column list, and the game modes of a list box
#include "versus_gui_script_layout.h"

extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count,
    unsigned int Size, int (__cdecl *Compare)(const void *, const void *));

TCHAR *IntToString(INT Value);

// Stores the text a column list sorts an item by. The name is invented: retail expands it here,
// taking the address of the element before it passes the text.
inline void SetSortString(FMultiColumnSortData &Data, const FString &Text)
{
    Data.SortString = Text;
}

// 1 for an ascending sort, -1 for a descending one. The name is invented.
INT SortDirection;
int __cdecl CompareSortData(const void *A, const void *B);

// UGUIMultiColumnList::execAddedItem
void UGUIMultiColumnList::execAddedItem(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    INT Item = SortData.AddZeroed();
    InvSortData.Add();
    const TCHAR *Suffix = IntToString(Item);
    SetSortString(SortData(Item), eventGetSortString(Item) + Suffix);
    SortData(Item).SortItem = Item;
    if (Item < InvSortData.Num())
        InvSortData(Item) = Item;
}

// UGUIMultiColumnList::execChangeSortOrder
void UGUIMultiColumnList::execChangeSortOrder(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    for (INT i = 0; i < SortData.Num(); i++) {
        SortData(i).SortItem = i;
        const TCHAR *Suffix = IntToString(SortData(i).SortItem);
        SetSortString(SortData(i), eventGetSortString(SortData(i).SortItem) + Suffix);
    }
}

// UGUIMultiColumnList::execSortList
void UGUIMultiColumnList::execSortList(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (SortColumn == -1)
        return;
    if (SortDescending)
        SortDirection = -1;
    else
        SortDirection = 1;
    qsort(&SortData(0), SortData.Num(), sizeof(FMultiColumnSortData), CompareSortData);
    for (INT i = 0; i < SortData.Num(); i++)
        if (SortData(i).SortItem >= 0 && SortData(i).SortItem < InvSortData.Num())
            InvSortData(SortData(i).SortItem) = i;
}

// UmoListEditBox_GameMode::execFillList
void UmoListEditBox_GameMode::execFillList(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    {
        FString Item("Multi");
        eventAddItem(Controller->eventGetStringGameMode(5), Item);
    }
    {
        FString Item("DiskHunt");
        eventAddItem(Controller->eventGetStringGameMode(4), Item);
    }
    {
        FString Item("DeathMatch");
        eventAddItem(Controller->eventGetStringGameMode(6), Item);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(Native);

void Driver_ColumnSort()
{
    Escape((Native)&UGUIMultiColumnList::execAddedItem);
    Escape((Native)&UGUIMultiColumnList::execChangeSortOrder);
    Escape((Native)&UGUIMultiColumnList::execSortList);
    Escape((Native)&UmoListEditBox_GameMode::execFillList);
}
