// versus_object_arrays_link.cpp -- RemoveItem for the object arrays, linked in as context
//
// Its caller passes `this` in edi, as link-time code generation chose; retail keeps one copy for
// every pointer type, at 0x10bd60. noinline stands for the callers this link does not have.
#include "versus_object_arrays.h"

// TArray<UObject *>::RemoveItem
template <> __declspec(noinline) INT TObjectArray<UObject *>::RemoveItem(UObject *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT i = 0; i < ArrayNum; i++)
        if ((*this)(i) == Item)
            FArray::Remove(i--, 1, sizeof(UObject *));
    return OriginalNum - ArrayNum;
}
