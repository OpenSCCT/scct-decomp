// bone_palette_queries.cpp -- which bone a place of a section's palette stands for
#include "skeletal_views.h"

// FindPaletteBone: the bone with a place in the palette, 0 when none has it. The name is invented.
INT FindPaletteBone(TMap<BYTE, BYTE> &Palette, INT Place)
{
    for (INT i = 0; i < Palette.Pairs.Num(); i++) {
        TMapBase<BYTE, BYTE>::TPair *Pairs = &Palette.Pairs(0);
        if (Place == Pairs[i].Value)
            return Pairs[i].Key;
    }
    return 0;
}

// operator<<: a bone and its place
FArchive &operator<<(FArchive &Ar, TMapBase<BYTE, BYTE>::TPair &Pair)
{
    return Ar << Pair.Key << Pair.Value;
}
