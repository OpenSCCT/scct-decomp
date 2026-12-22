// versus_new_object_item_create.cpp -- how the line that offers a new object begins
#include "versus_property_items.h"
#include "versus_property_sort.h"

// The class last chosen for a new object; the name is ours.
extern FString GLastNewObjectClass;

// FNewObjectItem::FNewObjectItem: offers the class chosen last time when it fits, otherwise the
// first class that can be made.
FNewObjectItem::FNewObjectItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
    UObjectProperty *InProperty)
    : FHeaderItem(InOwnerProperties, InParent, 0), Property(InProperty), ComboControl(0),
      HolderControl(0)
{
    UBOOL bLastFits = 0;
    UBOOL bNamed = 0;
    if ((Property->PropertyClass->ClassFlags & CLASS_Abstract)
        || !(Property->PropertyClass->ClassFlags & CLASS_EditInlineNew)) {
        TArray<UClass *> Classes;
        for (TObjectIterator<UClass> It; It; ++It)
            if (It->IsChildOf(Property->PropertyClass) && (It->ClassFlags & CLASS_EditInlineNew)
                && !(It->ClassFlags & CLASS_Abstract))
                Classes.AddItem(*It);
        Sort(&Classes(0), Classes.Num());
        for (INT i = 0; i < Classes.Num(); i++) {
            if (!bNamed) {
                ClassName = Classes(i)->GetName();
                bNamed = 1;
            }
            if (GLastNewObjectClass == Classes(i)->GetName())
                bLastFits = 1;
        }
    }
    if (bLastFits)
        ClassName = GLastNewObjectClass;
    else if (!bNamed)
        ClassName = Property->PropertyClass->GetName();
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);

void Driver_1e7c0(void **Mem, WPropertiesBase *Owner, FTreeItem **Items,
    UObjectProperty **Properties)
{
    Escape(&GMalloc);
    new (Mem[0]) FNewObjectItem(Owner, Items[0], Properties[0]);
    new (Mem[1]) FNewObjectItem(Owner, Items[1], Properties[1]);
}
