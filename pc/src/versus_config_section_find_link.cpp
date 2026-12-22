// versus_config_section_find_link.cpp -- looking up a section or a key, linked in as context
//
// Both callees take `this` in ebx, as link-time code generation chose; noinline stands for the
// callers this link does not have. They are units of their own (0x14480 and 0x142b0).
#include "versus_config_maps.h"

// TMapBase<FString, FConfigSection>::Find
template <> __declspec(noinline)
FConfigSection *TMapBase<FString, FConfigSection>::Find(const FString &Key)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext) {
        if (!_wcsicmp(*Pairs(i).Key, *Key))
            return &Pairs(i).Value;
    }
    return 0;
}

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
