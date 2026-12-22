// versus_projector_detach_remove_link.cpp -- removing one render information from an array
//
// Context for the link, never a unit of its own. The body follows the recorded unit at 0x10bd60,
// which the retail link shares between every array of pointers.
#include "versus_projector_detach_types.h"

// TArray<T>::RemoveItem (0x10bd60)
template <class T> __declspec(noinline) INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}
template INT TArray<FProjectorRenderInfo *>::RemoveItem(FProjectorRenderInfo *const &Item);
