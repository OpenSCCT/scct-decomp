// versus_actor_channel_replicate_link.cpp -- callees of UActorChannel::ReplicateActor, as link
// context
//
// The link derives the registers a function takes its arguments in from its body.
#include "versus_actor_channel.h"

// FClassNetCache::GetFromField, 0xe1b50 (name invented)
FFieldNetCache *FClassNetCache::GetFromField(UObject *Field)
{
    FFieldNetCache *Result = 0;
    for (FClassNetCache *Cache = this; Cache; Cache = Cache->Super) {
        Result = Cache->Map.FindRef(Field);
        if (Result)
            break;
    }
    return Result;
}

// TArray<INT>::AddUniqueItem, 0xc9bb0
template <class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    INT Index;
    for (Index = 0; Index < Num(); Index++)
        if ((*this)(Index) == Item)
            return Index;
    Index = Add();
    (*this)(Index) = Item;
    return Index;
}
template INT TArray<INT>::AddUniqueItem(const INT &Item);

// FArray::Remove, 0x119c0
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, size_t Count);
__declspec(noinline) void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_ReplicateActorCallees(FClassNetCache *Cache, FClassNetCache *Other, UObject *Field,
                                  TArray<INT> *Array, TArray<INT> *Second)
{
    Escape(&GMalloc);
    Escape(Cache->GetFromField(Field));
    Escape(Other->GetFromField(Cache->Class));
    INT Item = Array->Num();
    Array->AddUniqueItem(Item);
    Second->AddUniqueItem(Second->Num());
    void (FArray::*Function)(INT, INT, INT) = &FArray::Remove;
    Escape(&Function);
}
