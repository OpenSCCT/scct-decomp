// texture_directory_maps.cpp -- the maps and lists of the directory of a file with texels
#include "texture_directory_views.h"
#include "../core/array_archive.h"

// Retail calls these two instead of expanding them, so that their bodies may not be seen here.
template<> INT TArrayStorage<FTextureMap::TPair>::Add(INT Count, INT ElementSize);              // 0x7bba0
template<> INT TArrayStorage<TArray<FName> >::Add(INT Count, INT ElementSize);                  // 0x7bcd0

// GetTypeHash of map_template.h, with the name handed over by value, as both functions below need it
inline INT GetNameHash(FName Name) { return Name.GetIndex(); }

// TMapBase<FName, FStreamEntry *>::Rehash: makes the table of first pairs anew
template<> void TMapBase<FName, FStreamEntry *>::Rehash()
{
    INT *NewHash = new(L"HashMapHash") INT[HashCount];
    for (INT i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (INT i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = GetNameHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// TMapBase<FName, UTexture *>::Rehash: makes the table of first pairs anew
template<> void TMapBase<FName, UTexture *>::Rehash()
{
    INT *NewHash = new(L"HashMapHash") INT[HashCount];
    for (INT i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (INT i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = GetNameHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// The map from names to textures: the functions of map_template.h that retail keeps for it
template UTexture *&TMapBase<FName, UTexture *>::Add(const FName &, UTexture *const &);
template UTexture *&TMap<FName, UTexture *>::Set(const FName &, UTexture *const &);

// The list of the names of the textures of each zone
typedef TArray<TArray<FName> > ZoneNameList;
extern FArchive &(*const GStoreZoneNames)(FArchive &, ZoneNameList &) = &operator<<;
