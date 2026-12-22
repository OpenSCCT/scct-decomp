// versus_window_arrays_link.cpp -- RemoveItem for the arrays of windows, linked in as context
//
// The body follows the unit at 0x10bd60, the one copy retail keeps for every pointer type; the
// callers pass `this` in edi. Never a unit of its own; noinline stands for the callers this link
// does not have.
#include "versus_property_items.h"

// TArray<WWindow *>::RemoveItem
template <> __declspec(noinline) INT TArray<WWindow *>::RemoveItem(WWindow *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--, 1, sizeof(WWindow *));
    return OriginalNum - ArrayNum;
}

// TArray<WProperties *>::RemoveItem
template <> __declspec(noinline) INT TArray<WProperties *>::RemoveItem(WProperties *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--, 1, sizeof(WProperties *));
    return OriginalNum - ArrayNum;
}
