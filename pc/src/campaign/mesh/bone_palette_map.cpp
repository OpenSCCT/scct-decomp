// bone_palette_map.cpp -- the map from the bones of a skin section to the places that they take on the device
//
// The names TMapBase and TMap are those of Versus.
#include "../core/array_archive.h"
#include "../core/map_template.h"

typedef TMapBase<BYTE, BYTE> FBonePaletteMap;

template class TMapBase<BYTE, BYTE>;
template class TMap<BYTE, BYTE>;

// Walks over the pairs of a map. Retail has only the end of it on its own. The names are invented.
struct FBonePaletteIterator {
    FBonePaletteMap *Map;
    INT              Index;
    INT              unk_8;
    UBOOL            bRemoved;

    ~FBonePaletteIterator();
};

// FBonePaletteIterator::~FBonePaletteIterator: a map that lost pairs gets a shorter table
FBonePaletteIterator::~FBonePaletteIterator()
{
    if (bRemoved)
        Map->Relax();
}

// How an archive stores a pair of a bone and its place.
inline FArchive &operator<<(FArchive &Ar, FBonePaletteMap::TPair &Pair)
{
    return Ar << Pair.Key << Pair.Value;
}
FArchive &operator<<(FArchive &Ar, TArray<FBonePaletteMap::TPair> &Pairs);                  // 0xe49d0

// operator<<: how an archive stores the map. The table of first pairs is made anew.
FArchive &operator<<(FArchive &Ar, FBonePaletteMap &Map)
{
    Ar << Map.Pairs;
    if (Ar.IsLoading())
        Map.Rehash();
    return Ar;
}
