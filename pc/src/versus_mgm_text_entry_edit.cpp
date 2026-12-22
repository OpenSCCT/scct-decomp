// versus_mgm_text_entry_edit.cpp -- start and end of an edit in a text entry

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// MgmTextEntry::BeginEdit
void MgmTextEntry::BeginEdit()
{
    bEditing = true;
    SavedText = Text;
}

// MgmTextEntry::EndEdit
void MgmTextEntry::EndEdit(bool bRestore)
{
    if (bRestore)
        Text = SavedText;
    bEditing = false;
}
