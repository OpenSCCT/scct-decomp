// versus_gui_multicolumn_list_teardown.cpp -- destructors of GUIMultiColumnList and of its list of
// key bindings, generated at link time
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. The unwind code of both reaches the array destructors through link-time conventions.
#include "versus_gui_multicolumn_list_classes.h"
#include "versus_memory_operators.h"

// UGUIMultiColumnList::~UGUIMultiColumnList
UGUIMultiColumnList::~UGUIMultiColumnList()
{
    ConditionalDestroy();
}

// UBrowser_Keys::~UBrowser_Keys
UBrowser_Keys::~UBrowser_Keys()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the units.
void Driver_MultiColumnLists(UGUIMultiColumnList *List, UBrowser_Keys *Keys)
{
    List->UGUIMultiColumnList::~UGUIMultiColumnList();
    Keys->UBrowser_Keys::~UBrowser_Keys();
}
