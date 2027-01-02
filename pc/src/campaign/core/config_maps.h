// config_maps.h -- the engine's hash map with what the settings need of it: copies, and passes over all pairs
//
// A map keeps its pairs in an array and the index of the first pair of every hash value in a table. The names TMapBase
// and TMap are those of Versus, those of the members are invented.
#ifndef CAMPAIGN_CORE_CONFIG_MAPS_H
#define CAMPAIGN_CORE_CONFIG_MAPS_H

#include "containers.h"

DWORD appStrihash(const TCHAR *Data);                                   // 0x13f0
inline INT GetTypeHash(const FString &Key) { return appStrihash(*Key); }

// VIEW: part of TMapBase, to be joined with map_template.h. The copy constructor and the iterator are missing there.
template<class K, class V> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        K   Key;
        V   Value;

        // Takes copies of a key and its value
        TPair(const K &InKey, const V &InValue) : Key(InKey), Value(InValue) {}
    };

    TArray<TPair> Pairs;            // 0x00
    INT          *Hash;             // 0x0c
    INT           HashCount;        // 0x10

    // Starts without pairs and with a table for eight hash values
    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    // Copies the pairs and makes a table of its own
    TMapBase(const TMapBase &Other) : Pairs(Other.Pairs), Hash(0), HashCount(Other.HashCount) { Rehash(); }
    // Frees the table, then the pairs
    ~TMapBase()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
    TMapBase &operator=(const TMapBase &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        return *this;
    }

    void Rehash();
    // Halves the table while it is too long for the pairs.
    void Relax()
    {
        while (HashCount > Pairs.Num() * 2 + 8)
            HashCount /= 2;
        Rehash();
    }
    void Empty()
    {
        Pairs.Empty();
        HashCount = 8;
        Rehash();
    }
    V &Add(const K &InKey, const V &InValue);
    INT Remove(const K &InKey)
    {
        INT Count = 0;
        for (INT i = Pairs.Num() - 1; i >= 0; i--)
            if (Pairs(i).Key == InKey) {
                Pairs.Remove(i);
                Count++;
            }
        if (Count)
            Relax();
        return Count;
    }
    V *Find(const K &Key)
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }
};

// TMapBase::Rehash: makes the table of first pairs anew
template<class K, class V> void TMapBase<K, V>::Rehash()
{
    INT *NewHash = new(L"HashMapHash") INT[HashCount];
    for (INT i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (INT i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// TMapBase::Add: a new pair, without a look for one with the same key
template<class K, class V> V &TMapBase<K, V>::Add(const K &InKey, const V &InValue)
{
    TPair &Pair = *new(Pairs) TPair(InKey, InValue);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// VIEW: part of TMap, to be joined with map_template.h
template<class K, class V> class TMap : public TMapBase<K, V> {
public:
    // Starts without pairs, as TMapBase does
    TMap() {}
    TMap(const TMap &Other) : TMapBase<K, V>(Other) {}
    TMap &operator=(const TMap &Other)
    {
        TMapBase<K, V>::operator=(Other);
        return *this;
    }
    V &Set(const K &InKey, const V &InValue);
    V FindRef(const K &Key)
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return Pairs(i).Value;
        return 0;
    }
};

// TMap::Set: changes the value of a key, or adds the pair
template<class K, class V> V &TMap<K, V>::Set(const K &InKey, const V &InValue)
{
    for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == InKey) {
            Pairs(i).Value = InValue;
            return Pairs(i).Value;
        }
    return Add(InKey, InValue);
}

// Goes through the pairs of a map in the order they were added. A pass that removed pairs makes the table of the map
// smaller at its end. The name is invented.
template<class K, class V> class TMapIterator {
public:
    TMapIterator(TMapBase<K, V> &InMap) : Map(InMap), Pairs(InMap.Pairs), Index(0), Removed(0) {}
    // Lets the map shorten its table when the pass removed pairs
    ~TMapIterator()
    {
        if (Removed)
            Map.Relax();
    }
    void operator++() { ++Index; }
    operator UBOOL() const { return Index < Pairs.Num(); }
    K &Key() const { return Pairs(Index).Key; }
    V &Value() const { return Pairs(Index).Value; }

private:
    TMapBase<K, V> &Map;
    TArray<typename TMapBase<K, V>::TPair> &Pairs;
    INT Index;
    INT Removed;
};

#endif // CAMPAIGN_CORE_CONFIG_MAPS_H
