// versus_load_map_storage.cpp -- the memory cache (0x10ca77f0), built without /GL
//
// UGameEngine::LoadMap reads a member of the cache 0x10024 bytes into it. The link needs the whole
// object to name that address. Context for the link of LoadMap, never a unit.
#include "versus_load_map_layout.h"

FMemCache GCache;
