// versus_sbase_hud_kind_of.h -- the class test of UObject, in line, for the HUD functions in which
// retail expands some of its uses and calls the others
#ifndef VERSUS_SBASE_HUD_KIND_OF_H
#define VERSUS_SBASE_HUD_KIND_OF_H

#include "versus_sbase_hud_scene.h"

// UObject::IsKindOfClass (0x92b40, name invented): whether the object is of a class or of one made
// from it
inline UBOOL UObject::IsKindOfClass(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

#endif // VERSUS_SBASE_HUD_KIND_OF_H
