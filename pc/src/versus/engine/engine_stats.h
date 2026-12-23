#ifndef VERSUS_ENGINE_ENGINE_STATS_H
#define VERSUS_ENGINE_ENGINE_STATS_H

#include "../../unreal_types.h"
#include "stats_arrays.h"
#if !defined(VERSUS_GAME_PAWN_PAWN_ACTION_EVENTS_H)
#include "../object/object_unmerged.h"
#endif

template<class Key, class Value> class TMap {
    struct TPair {
        INT HashNext;
        Key Object;
        Value Data;
    };
    TArray<TPair> Pairs;
    INT *Hash, HashCount;
    void Rehash();
public:
    INT Num() const { return Pairs.Num(); }

    class TIterator {
        TMap &Owner;
        TArray<TPair> &Pairs;
        INT Index;

    public:
        TIterator(TMap &Map) : Owner(Map), Pairs(Map.Pairs), Index(0) {}
        void operator++() { ++Index; }
        operator UBOOL() const { return Index < Pairs.Num(); }
        Key &GetKey() const { return Pairs(Index).Object; }
        Value &GetValue() const { return Pairs(Index).Data; }
    };

    TMap() : Hash(0), HashCount(8) { Rehash(); }
};


template<class Key, class Value> void TMap<Key, Value>::Rehash()
{
    INT *newHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    for (INT i = 0; i < HashCount; ++i)
        newHash[i] = -1;
    for (i = 0; i < Pairs.Num(); ++i) {
        TPair &pair = Pairs(i);
        INT index = (pair.Object ? pair.Object->Index : 0) & (HashCount - 1);
        pair.HashNext = newHash[index];
        newHash[index] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = newHash;
}

#include "engine_stats_data.h"

#endif
