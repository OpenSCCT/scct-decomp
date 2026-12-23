// text_entry_edit.cpp -- start and end of an edit in a text entry

#include "heap.h"
#include "contents.h"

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
