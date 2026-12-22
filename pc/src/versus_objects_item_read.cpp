// versus_objects_item_read.cpp -- the values a set of objects shares
#include "versus_property_items.h"

// Writes the array's elements to an archive, or reads them back.
FArchive &operator<<(FArchive &Ar, TArray<UObject *> &Array);

// FObjectsItem::Serialize
void FObjectsItem::Serialize(FArchive &Ar)
{
    FPropertyItemBase::Serialize(Ar);
    Ar << Objects;
}

// FObjectsItem::GetReadAddress: where the child's value lies in the first object, or null when
// the objects do not all hold the same value.
BYTE *FObjectsItem::GetReadAddress(FTreeItem *InChild, UBOOL bRequireSingle)
{
    FPropertyItem *Child = static_cast<FPropertyItem *>(InChild);
    if (!Objects.Num())
        return 0;
    if (bRequireSingle && Objects.Num() > 1)
        return 0;
    if (Cast<UArrayProperty>(Child->Property->GetOuter())) {
        INT Num0 = ((FArray *)Child->Parent->GetBase((BYTE *)Objects(0)))->Num();
        for (INT i = 1; i < Objects.Num(); i++)
            if (Num0 != ((FArray *)Child->Parent->GetBase((BYTE *)Objects(i)))->Num())
                return 0;
    }
    BYTE *Base = Child->GetBase((BYTE *)Objects(0));
    if (Cast<UArrayProperty>(Child->Property)) {
        INT Num0 = ((FArray *)Child->GetBase((BYTE *)Objects(0)))->Num();
        for (INT i = 1; i < Objects.Num(); i++)
            if (Num0 != ((FArray *)Child->GetBase((BYTE *)Objects(i)))->Num())
                return 0;
    } else {
        for (INT i = 1; i < Objects.Num(); i++)
            if (!Child->Property->Identical(Base, Child->GetBase((BYTE *)Objects(i))))
                return 0;
    }
    return Base;
}
