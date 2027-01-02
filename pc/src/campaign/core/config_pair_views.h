// config_pair_views.h -- the maps of the settings for the functions of their pairs
//
// The maps stand here once more because retail expands the copy of a section in the functions of the pairs and calls
// the copy of a file there. The classes of config_cache_ini.h give the opposite.
#ifndef CAMPAIGN_CORE_CONFIG_PAIR_VIEWS_H
#define CAMPAIGN_CORE_CONFIG_PAIR_VIEWS_H

#include "compiled_out_check.h"
#include "containers.h"

// VIEW: part of TMapBase, to be joined with map_template.h
template<class K, class V> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        K   Key;
        V   Value;

        // Takes copies of a key and its value
        TPair(const K &InKey, const V &InValue) : Key(InKey), Value(InValue) {}
    };

    TArray<TPair> Pairs;        // 0x00
    INT          *Hash;         // 0x0c
    INT           HashCount;    // 0x10

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    // FAKEMATCH: an inline constructor without force. The original file has the whole cache before the pairs, and the
    // compiler expands the copy of a section there by itself.
    __forceinline TMapBase(const TMapBase &Other) : Pairs(Other.Pairs), Hash(0), HashCount(Other.HashCount) { Rehash(); }
    ~TMapBase();
    void Rehash();
    // Halves the table while it is too long for the pairs.
    void Relax()
    {
        while (HashCount > Pairs.Num() * 2 + 8)
            HashCount /= 2;
        Rehash();
    }
    // Takes out all pairs of a key and tells how many there were. The assertions are inferred: with them the compiler
    // leaves the comparison and the removal as calls, as retail has them.
    INT Remove(const K &InKey)
    {
        INT Count = 0;
        for (INT i = Pairs.Num() - 1; i >= 0; i--) {
            check(i >= 0);
            check(i < Pairs.Num());
            check(Pairs.Num() <= Pairs.ArrayMax);
            check(Pairs.ArrayMax >= 0);
            if (Pairs(i).Key == InKey) {
                Pairs.Remove(i);
                Count++;
            }
        }
        if (Count)
            Relax();
        return Count;
    }
};

// VIEW: part of FConfigSection, to be joined with config_cache_ini.h
class FConfigSection : public TMapBase<FString, FString> {
public:
    // FAKEMATCH: the copy constructor that the compiler writes, see TMapBase
    __forceinline FConfigSection(const FConfigSection &Other) : TMapBase<FString, FString>(Other) {}
};

// VIEW: part of FConfigFile, to be joined with config_cache_ini.h
class FConfigFile : public TMapBase<FString, FConfigSection> {
public:
    UBOOL Dirty;                // 0x14, it differs from the file
    UBOOL NoSave;               // 0x18

    // Starts without sections
    FConfigFile() : Dirty(0), NoSave(0) {}
    FConfigFile(const FConfigFile &Other);                              // 0x23e40
};

#endif // CAMPAIGN_CORE_CONFIG_PAIR_VIEWS_H
