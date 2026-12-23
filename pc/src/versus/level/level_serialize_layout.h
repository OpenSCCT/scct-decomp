// level_serialize_layout.h -- the archive, map and level members ULevel::Serialize uses
//
// Offsets come from the function at 0xf5f00. Names without a known origin are invented.
#ifndef VERSUS_LEVEL_LEVEL_SERIALIZE_LAYOUT_H
#define VERSUS_LEVEL_LEVEL_SERIALIZE_LAYOUT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"
#include "../core/app_stricmp.h"
#include "../core/string_compare.h"

template<class T> __forceinline TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}


template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

// A hash map: its pairs in the order they were added, and the chains that index them.
template <class TK, class TI> class TMapBase {
public:
    class TPair {
    public:
        TPair(const TCHAR *InKey, const TCHAR *InValue) : Key(InKey), Value(InValue) {}
        TPair(const TPair &Other)
            : HashNext(Other.HashNext), Key(Other.Key), Value(Other.Value) {}
        __declspec(noinline) ~TPair() {}

        INT HashNext;
        TK  Key;
        TI  Value;
    };

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    ~TMapBase();
    TMapBase &operator=(const TMapBase &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        return *this;
    }
    void Rehash();
    TI &Add(const TCHAR *InKey, const TCHAR *InValue);
    TI &Set(const TCHAR *InKey, const TCHAR *InValue);

    friend FArchive &operator<<(FArchive &Ar, TMapBase &Map)
    {
        Ar << Map.Pairs;
        if (Ar.IsLoading())
            Map.Rehash();
        return Ar;
    }

    TArray<TPair> Pairs;
    INT          *Hash;
    INT           HashCount;
};
typedef TMapBase<FString, FString> FStringMap;

// Retail keeps these two out of line, at 0x14ef0 and 0x14980, for callers the link does not have.
template <> __declspec(noinline) inline void TArray<FStringMap::TPair>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~TPair();
    FArray::Remove(Index, Count, sizeof(FStringMap::TPair));
}
template <> __declspec(noinline) inline TArray<FStringMap::TPair>::~TArray()
{
    Remove(0, ArrayNum);
}

// Facts about the machine; the two members are named for what the level does with them.
struct FPlatformInfo {
    BYTE unk_0[0x68];
    INT  bCooking;                  // +0x68, name invented
    BYTE unk_6c[0x78 - 0x6c];
    INT  TargetPlatform;            // +0x78, name invented
};
extern FPlatformInfo *GPlatformInfo;

class UModel;
class AActor;

#include "../geometric/level_index.h"

class ULevelBase : public UObject {
public:
    virtual void Serialize(FArchive &Ar);

    BYTE unk_28[0x13c - 0x28];
};

class ULevel : public ULevelBase {
public:
    virtual void Serialize(FArchive &Ar);

    UModel         *Model;              // +0x13c
    UBOOL           bPCModel;           // +0x140, this name and the next three are invented
    UModel         *PCModel;            // +0x144
    UBOOL           bConsoleModel;      // +0x148
    UModel         *ConsoleModel;       // +0x14c
    UObject        *unk_150[16];
    DOUBLE          TimeSeconds;        // +0x190
    FStringMap      TravelInfo;         // +0x198
    BYTE            unk_1ac[0x39e8 - 0x1ac];
    FGeometricIndex GeometricIndex;     // +0x39e8
    TArray<FGeometricElement *> FoundElements;  // +0x3a3c
    BYTE            unk_3a48[0x3a4c - 0x3a48];
    AActor         *FirstDeleted;       // +0x3a4c
};

#endif // VERSUS_LEVEL_SERIALIZE_LAYOUT_H
