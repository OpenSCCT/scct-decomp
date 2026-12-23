// string_pair_map.h -- the engine's hash map between strings
#ifndef VERSUS_CORE_STRING_PAIR_MAP_H
#define VERSUS_CORE_STRING_PAIR_MAP_H

#include "../object/property_core_2.h"

// An entry of a map from strings to strings, 0x1c bytes.
struct TPairStringString {
    INT HashNext;
    FString Key;
    FString Value;

    ~TPairStringString();
};

// The engine's hash map between strings.
class TStringMap {
public:
    INT Remove(const TCHAR *InKey);
    void Rehash();

protected:
    // Removes elements with their destructors.
    void RemovePairs(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&Pair(i))->~TPairStringString();
        Pairs.Remove(Index, Count, sizeof(TPairStringString));
    }
    TPairStringString &Pair(INT Index)
    {
        return static_cast<TPairStringString *>(Pairs.Data)[Index];
    }
    // Gives memory back once the table is much larger than its pairs need.
    void Relax()
    {
        while (HashCount > Pairs.Num() * 2 + 8)
            HashCount /= 2;
        Rehash();
    }

    FArray Pairs;
    INT *Hash;
    INT HashCount;
};

#endif
