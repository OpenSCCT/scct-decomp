// load_map_storage.cpp -- the memory cache, built without /GL
// The link needs the whole object to name that address. Context for the link of LoadMap, never a
// unit.
#include "load_map_layout.h"

FMemCache GCache;
