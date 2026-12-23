// arrays_link.cpp -- RemoveItem for the arrays of windows, linked in as context
#include "property_items.h"

// TArray<WWindow *>::RemoveItem
template <> __declspec(noinline) INT TArray<WWindow *>::RemoveItem(WWindow *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            FArray::Remove(Index--, 1, sizeof(WWindow *));
    return OriginalNum - ArrayNum;
}

// TArray<WProperties *>::RemoveItem
template <> __declspec(noinline) INT TArray<WProperties *>::RemoveItem(WProperties *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            FArray::Remove(Index--, 1, sizeof(WProperties *));
    return OriginalNum - ArrayNum;
}
