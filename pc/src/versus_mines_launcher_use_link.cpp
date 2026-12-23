// versus_mines_launcher_use_link.cpp -- link context for ASGadMultiMinesLauncher::execUseMine
//
// Never a unit of its own.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

// UObject::IsA: whether the object is of a class or of one made from it. The real body, which
// ends in '% SomeBase->Prime == 0', leaves the register of 'this' alone and the link then keeps
// values in it across the call. Retail does not. The shift makes this body use that register.
// FAKEMATCH: the original is UObject::IsA, 0x92b40, recorded from versus_leaf_092b40.cpp
__declspec(noinline) UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == Class->PrimeProduct >> (SomeBase->Prime & 31);
}
