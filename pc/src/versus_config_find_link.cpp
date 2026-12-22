// versus_config_find_link.cpp -- finding a key in a configuration section, linked in as context
//
// Its caller passes `this` in ebx, as link-time code generation chose. The function is a unit of
// versus_vd2_item_0079.cpp; noinline stands for the callers this link does not have.
#include "versus_config_maps.h"

// TMapBase<FString, FString>::Find
template <> __declspec(noinline)
FString *TMapBase<FString, FString>::Find(const FString &Key)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext) {
        if (!_wcsicmp(*Pairs(i).Key, *Key))
            return &Pairs(i).Value;
    }
    return 0;
}
