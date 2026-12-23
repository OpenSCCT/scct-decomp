// gui_string_constructors.cpp -- constructors of the GUI script classes that hold arrays
// of strings
//
// The only work left to each constructor is its vtable, its parent and the element constructors
// of the string arrays, which leave the strings alone.
#include "../object/object_construction.h"
#include "../core/string_no_init.h"
#include "multi_column_sort_data.h"
#include "gui_controls.h"

// UGUIMultiColumnList::UGUIMultiColumnList
UGUIMultiColumnList::UGUIMultiColumnList()
{
}

// InternalConstructor
void UGUIStyles::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UGUIStyles;
}

// InternalConstructor
void UGUIMultiColumnList::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UGUIMultiColumnList;
}

// InternalConstructor
void UBrowser_Keys::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UBrowser_Keys;
}

// Scaffolding for the link, not part of the unit.
void Driver_GuiConstructors(void *Storage)
{
    UGUIStyles::InternalConstructor(Storage);
    UGUIMultiColumnList::InternalConstructor(Storage);
    UBrowser_Keys::InternalConstructor(Storage);
}
