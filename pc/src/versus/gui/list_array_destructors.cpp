// list_array_destructors.cpp -- the destructors of UGUIList::Elements and
// UGUIMultiColumnList::SortData, which the unwind code of both classes calls
//
// Element layouts are those of the script package GUI. TArrayNoInit is an array member whose
// constructor leaves it alone; level/level_class_members.h uses the same name.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

// TArray::Remove
template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        ((T *)Data)[i].~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// GUI.GUI.GUIListElem
struct FGUIListElem {
    FString        Item;
    class UObject *ExtraData;   // 0x0c
    FString        ExtraStrData;
};

// GUI.GUIMultiColumnList.MultiColumnSortData
struct FMultiColumnSortData {
    FString SortString;
    INT     SortItem;           // 0x0c
};

// Scaffolding for the link, not part of the units.
void Driver_ListArrays(TArrayNoInit<FGUIListElem> *Elements,
                       TArrayNoInit<FMultiColumnSortData> *SortData)
{
    Elements[0].~TArrayNoInit<FGUIListElem>();
    Elements[1].~TArrayNoInit<FGUIListElem>();
    SortData[0].~TArrayNoInit<FMultiColumnSortData>();
    SortData[1].~TArrayNoInit<FMultiColumnSortData>();
}
