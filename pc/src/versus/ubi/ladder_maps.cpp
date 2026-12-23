// ladder_maps.cpp -- the maps of the ubi.com library's ladder client
#include "services.h"
#include "pointer_map_range.h"

template class clPointerMap<unsigned int, CLadderResults*>;
template class clPointerMap<unsigned int, clDataList*>;
