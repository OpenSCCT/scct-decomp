// sound_array_base_index.cpp -- TArray<USound *>::operator() from an optimized source
//
// Context for the link, never a unit of its own: retail's copy at 0xac2d0 is optimized.
#include "../build.h"
#include "../static_mesh/static_mesh_arrays.h"

class USound;

USound *&FirstSound(TArray<USound *> &Sounds)
{
    return Sounds(0);
}
