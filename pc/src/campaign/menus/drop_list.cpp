// drop_list.cpp -- a list that opens below a button and shows its choice on it
#include "drop_list.h"

// CDropList::GetText: the text of the chosen line, false without lines; class and method names are invented
bool CDropList::GetText(FString &Text) const
{
    if (!List->IsEmpty()) {
        Text = List->GetLineText(List->selected);
        return true;
    }
    return false;
}

// CDropList::SetLocked: whether the player can open the list; class and method names are invented
void CDropList::SetLocked(bool bLocked)
{
    Button->SetEnabled(!bLocked);
}
