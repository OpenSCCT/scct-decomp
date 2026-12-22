// versus_window_item_exchange.cpp -- an item's state to and from the control that shows it
#include "versus_build.h"
#include "unreal_types.h"

// What the item asks of the object that edits its value.
class UnkClass_213650_Source {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual DWORD GetState();
};

// What the item asks of the object that shows it.
class UnkClass_213620_View {
public:
    virtual void VirtualSlot0();
    virtual void SetValue(INT Value);
    virtual void VirtualSlot2();
    virtual void SetEnabled(UBOOL bEnabled);
};

struct UnkStruct_213620 {
    INT unk_0, unk_4, unk_8, unk_c;
    DWORD State;
    UnkClass_213650_Source *Source;
    INT Value;
    INT unk_1c, unk_20, unk_24, unk_28;
    UnkClass_213620_View *View;
};

// The class of the vtable at 0x10c0dfb8, which no registration or string names.
class UnkClass_10c0dfb8 {
public:
    virtual void UnkFunc_10b13620(UnkStruct_213620 *Item);
    virtual void UnkFunc_10b13650(UnkStruct_213620 *Item);
};

// UnkFunc_10b13620: shows whether the item is enabled and its value.
void UnkClass_10c0dfb8::UnkFunc_10b13620(UnkStruct_213620 *Item)
{
    if (Item->View) {
        Item->View->SetEnabled(Item->State & 1);
        Item->View->SetValue(Item->Value);
    }
}

// UnkFunc_10b13650: takes the item's state from its source.
void UnkClass_10c0dfb8::UnkFunc_10b13650(UnkStruct_213620 *Item)
{
    if (Item->Source)
        Item->State = Item->Source->GetState();
}
