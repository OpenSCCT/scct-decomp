// versus_ubi_pointer_map_erase.cpp -- erasing by key from the maps of the cryptography objects
#include "versus_ubi_pointer_map.h"

class HashAlgorithm;

// clPointerMap::EraseKey: the same code serves the maps of every kind of object.
template class clPointerMap<void*, HashAlgorithm*>;
