// versus_ubi_ladder_maps.cpp -- the maps of the ubi.com library's ladder client
#include "versus_ubi_services.h"
#include "versus_ubi_pointer_map_range.h"

template class clPointerMap<unsigned int, CLadderResults*>;
template class clPointerMap<unsigned int, clDataList*>;
