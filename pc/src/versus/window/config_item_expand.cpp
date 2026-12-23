// config_item_expand.cpp -- the lines below the configuration window's class item
#include "property_items.h"

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FObjectConfigItem::Expand: a line for each property of the class that the configuration keeps.
void FObjectConfigItem::Expand()
{
    LazyLoadClass();
    if (Class) {
        if (!Children.Num()) {
            ((UObject *)&Class->Defaults(0))->LoadConfig(1);
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Class); It; ++It)
                if (AcceptFlags(It->PropertyFlags)
                    && (Class == It->GetOwnerClass() || !(It->PropertyFlags & CPF_GlobalConfig))
                    && (Category == NAME_None || It->Category == Category))
                    Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It,
                        It->GetFName(), It->Offset, -1, 666));
        }
        FTreeItem::Expand();
    } else {
        Expandable = 0;
        Redraw();
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ConfigItemExpand(FObjectConfigItem *Item)
{
    Escape(&GMalloc);
    Item->FObjectConfigItem::Expand();
}
