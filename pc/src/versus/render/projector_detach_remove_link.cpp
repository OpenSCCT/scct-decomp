// projector_detach_remove_link.cpp -- removing one render information from an array
#include "projector_detach_types.h"

// TArray<T>::RemoveItem
template <class T> __declspec(noinline) INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}
template INT TArray<FProjectorRenderInfo *>::RemoveItem(FProjectorRenderInfo *const &Item);
