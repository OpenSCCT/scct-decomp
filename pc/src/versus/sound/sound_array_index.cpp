// sound_array_index.cpp -- indexing the sounds of a multiple sound
//
// The source around this function in retail (0xe57d0 to 0xe5aed) was compiled without optimization.
// The link kept its copy of the accessor for the whole program, so no caller expands it.
#pragma optimize("", off)
#include "../build.h"
#include "../core/no_init_array_index.h"

class USound;

// Scaffolding for the link, not part of the unit.
USound *&Driver_Index(TArrayNoInit<USound *> &Sounds, INT Index)
{
    return Sounds(Index);
}
