// animation_group_archives.cpp -- how a package stores the named parts of a set of animations
#include "skeletal_views.h"

// Retail calls these in the code of this file.
template<> void TArray<FNamedRange>::Empty(INT Slack);                                      // 0xe3e10
void *operator new(size_t Size, TArray<FNamedRange> &Array);                                // 0xdf220
FArchive &operator<<(FArchive &Ar, FNamedRange &Range);                                     // 0xce2f0

// One named part. The name is invented.
inline FArchive &StoreRange(FArchive &Ar, FNamedRange &Range)
{
    return Ar << Range.Name << Range.First << Range.Count;
}

// operator<<: the named parts
// FAKEMATCH: one operator<< for both directions. Retail calls it when it loads and has it in line when it saves.
FArchive &operator<<(FArchive &Ar, TArray<FNamedRange> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FNamedRange), Array.ArrayMax * sizeof(FNamedRange));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(Array) FNamedRange;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            StoreRange(Ar, Array(i));
    }
    return Ar;
}
