// versus_startup_array_globals.cpp -- single global arrays, constructed at startup
#include "versus_static_mesh_arrays.h"
#include "versus_core_math.h"

// The boxes of collision nodes read from old packages, until they are packed into the nodes.
TArray<FBox> GLegacyNodeBoxes;                  // RVA 0x3bfd4c

// The byte strings the network drivers take their keys from.
TArray<const BYTE *> GEncryptionKeySources;     // RVA 0x3bc5dc
