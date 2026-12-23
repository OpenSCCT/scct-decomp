// linkers.cpp -- destructors of the package loader and the network package map
#include "linkers.h"
#include "../core/memory_operators.h"
#include "object_destroy.h"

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
