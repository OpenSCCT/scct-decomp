// versus_core_linkers.cpp -- destructors of the package loader and the network package map
#include "versus_core_linkers.h"
#include "versus_memory_operators.h"

// ULinkerLoad::~ULinkerLoad
ULinkerLoad::~ULinkerLoad()
{
    ConditionalDestroy();
}

// UPackageMap::~UPackageMap
UPackageMap::~UPackageMap()
{
    ConditionalDestroy();
}
