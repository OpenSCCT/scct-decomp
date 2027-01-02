// map_template.h -- the engine's hash map
//
// A map keeps its pairs in an array and the index of the first pair of every hash value in a table. The names TMapBase
// and TMap are those of Versus, those of the members are invented.
#ifndef CAMPAIGN_CORE_MAP_TEMPLATE_H
#define CAMPAIGN_CORE_MAP_TEMPLATE_H

#include "containers.h"
#include "../object/object.h"

inline INT GetTypeHash(INT Value) { return Value; }
inline INT GetTypeHash(DWORD Value) { return Value; }
inline INT GetTypeHash(const UObject *Object) { return Object ? Object->GetIndex() : 0; }
inline INT GetTypeHash(const FName &Name) { return Name.GetIndex(); }

template<class K, class V> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        K   Key;
        V   Value;

        TPair(const K &InKey, const V &InValue) : Key(InKey), Value(InValue) {}
    };

    TArray<TPair> Pairs;            // 0x00
    INT          *Hash;             // 0x0c
    INT           HashCount;        // 0x10

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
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

template<class K, class V> class TMap : public TMapBase<K, V> {
public:
    TMap() {}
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

#endif // CAMPAIGN_CORE_MAP_TEMPLATE_H
