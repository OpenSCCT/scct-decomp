// bone_palette_walk.cpp -- a walk over the bones of a section
#include "../core/config_maps.h"

inline INT GetTypeHash(BYTE Key) { return Key; }

// TMapIterator: the walk over a map from byte to byte. Retail keeps its constructor and its test beside the code of the meshes.
template class TMapIterator<BYTE, BYTE>;
