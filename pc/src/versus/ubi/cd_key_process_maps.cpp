// cd_key_process_maps.cpp -- the map that owns every CCDKeyProcess
//
// The type information of the image names it clPointerMap<void*, CCDKeyProcess*>.
#include "cd_key_process.h"
#include "pointer_map_range.h"

template class clPointerMap<void*, CCDKeyProcess*>;
