// property_item_focus_users.cpp -- ordinary callers of what FPropertyItem::OnItemSetFocus
// calls, linked in as context

#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"

class UClass;

// UseFocusCallees
void UseFocusCallees(const UObject *Object, UClass *Base, TArray<FName> *Names)
{
    if (Object->IsA(Base))
        Names->~TArray<FName>();
}
