// string_map_copies.cpp -- constructors of the two maps that hold the settings of an .ini file
//
// The source file of the map list kept copies of them, as it used FConfigCacheIni.
#include "../core/containers.h"

// VIEW: part of TMapBase, to be joined with core/map_template.h, which has no copy constructor yet.
template<class K, class V> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        K   Key;
        V   Value;
    };

    TArray<TPair> Pairs;            // 0x00
    INT          *Hash;             // 0x0c
    INT           HashCount;        // 0x10

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    TMapBase(const TMapBase &Other) : Pairs(Other.Pairs), Hash(0), HashCount(Other.HashCount)
    {
        Rehash();
    }
    ~TMapBase();

    void Rehash();
};

typedef TMapBase<FString, FString> FSectionMap;             // the keys and values of a section
typedef TMapBase<FString, FSectionMap> FFileMap;            // the sections of a file

// TMapBase<FString, FString>::TMapBase: a section without values. The names of the class and its
// members are those of core/map_template.h.
template FSectionMap::TMapBase();
// TMapBase<FString, FString>::TMapBase: a copy of a section
template FSectionMap::TMapBase(const FSectionMap &);
// TMapBase<FString, TMapBase<FString, FString> >::TMapBase: a copy of all sections of a file
template FFileMap::TMapBase(const FFileMap &);
