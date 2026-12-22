// versus_name_array_link.cpp -- AddUniqueItem for names, linked in as context
//
// The body follows the unit versus-vd-c9bb0, the one copy retail keeps for every four-byte
// element. Never a unit of its own; noinline stands for the callers this link does not have.
#include "versus_property_core.h"

// TArray<FName>::AddUniqueItem
template <> __declspec(noinline) INT TArray<FName>::AddUniqueItem(const FName &Item)
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return AddItem(Item);
}
