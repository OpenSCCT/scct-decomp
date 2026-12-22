// versus_level_sort_actor_link.cpp -- what ULevel::SortActor calls, linked in as context
//
// The bodies follow the retail functions at the given offsets. Never a unit. noinline stands for
// the callers this link does not have.
#include "versus_level_actor_lists.h"

// 0x1efa0
template <class T> __declspec(noinline) INT TArray<T>::AddItem(const T &Item)
{
    INT Index = FArray::Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}
template class TArray<AActor *>;

// 0xf8d50, 0xf8d10
__declspec(noinline) UBOOL ULevel::IsFirstKind(AActor *Actor) { return Actor->IsA(GListClass_9241c); }
__declspec(noinline) UBOOL ULevel::IsSecondKind(AActor *Actor) { return Actor->IsA(GListClass_92420); }

// 0xf8cd0, 0xf8c90, 0xf8c50, 0xf8c10, 0xf8bd0, 0xf8b90
__declspec(noinline) UBOOL ULevel::IsKind_7c(AActor *Actor) { return Actor->IsA(GListClass_92424); }
__declspec(noinline) UBOOL ULevel::IsKind_8c(AActor *Actor) { return Actor->IsA(GListClass_92428); }
__declspec(noinline) UBOOL ULevel::IsKind_9c(AActor *Actor) { return Actor->IsA(GListClass_9242c); }
__declspec(noinline) UBOOL ULevel::IsKind_ac(AActor *Actor) { return Actor->IsA(GListClass_92430); }
__declspec(noinline) UBOOL ULevel::IsKind_bc(AActor *Actor) { return Actor->IsA(GListClass_92434); }
__declspec(noinline) UBOOL ULevel::IsKind_cc(AActor *Actor) { return Actor->IsA(GListClass_92438); }

// 0xf5080
__declspec(noinline) UBOOL ULevel::NeedsNetwork(AActor *Actor)
{
    if (!Actor)
        return 0;
    if (Actor == Actors(0) || IsFirstKind(Actor) || IsSecondKind(Actor))
        return 1;
    if (!Actor->unk_2dd)
        return 0;
    if (!Actor->unk_2e8_11)
        return 1;
    if (Actor->unk_2d1 && (Actor->unk_2e8_17 || Actor->Physics == 0x16))
        return 1;
    return Actor->unk_2ec_3;
}
