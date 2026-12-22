// versus_objects_item_states.cpp -- the states offered for an object's initial state
#include "versus_property_items.h"

#define STATE_Editable 0x01

class UState : public UStruct {
public:
    INT unk_68[4];
    DWORD StateFlags;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// FObjectsItem::GetStates: the names of the states of the objects' class marked for the editor.
void FObjectsItem::GetStates(TArray<FName> &Names)
{
    if (BaseClass)
        for (TFieldIterator<UState> It(BaseClass); It; ++It)
            if (It->StateFlags & STATE_Editable)
                Names.AddUniqueItem(It->GetFName());
}

// Scaffolding for the link, not part of the unit.
void Driver_ObjectsItemStates(FObjectsItem *Item, TArray<FName> *Names)
{
    Item->FObjectsItem::GetStates(*Names);
}
