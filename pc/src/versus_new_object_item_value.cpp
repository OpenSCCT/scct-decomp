// versus_new_object_item_value.cpp -- what the line that offers a new object does with its choice
#include "versus_property_items.h"

// FNewObjectItem::OnItemKillFocus: remembers the chosen class.
void FNewObjectItem::OnItemKillFocus(UBOOL bAbort)
{
    if (!bAbort)
        ClassName = ComboControl->GetString(ComboControl->GetCurrent());
    delete ComboControl;
    ComboControl = 0;
    delete HolderControl;
    HolderControl = 0;
    FHeaderItem::OnItemKillFocus(bAbort);
}

// FNewObjectItem::OnNew: asks the owner of the window to make the object.
void FNewObjectItem::OnNew()
{
    UObject *Outer = GetParentObject();
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(Parent,
            *FString::Printf(L"NEWOBJECT CLASS=%s PARENT=%s", *ClassName, Outer->GetPathName()));
    FTreeItem *PropertyLine = Parent;
    PropertyLine->Collapse();
    PropertyLine->Expand();
    PropertyLine->Children(0)->Expand();
}

// The original is the literal L"", which the executable keeps in its zero-filled data. The name is
// ours.
extern const TCHAR NewObjectItemCaption[];

// FNewObjectItem::GetCaption
FString FNewObjectItem::GetCaption()
{
    return FString(NewObjectItemCaption);
}
