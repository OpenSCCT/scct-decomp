// versus_package_map_link.cpp -- constructors the package map calls, linked in as context
#include "versus_package_map.h"

// FPackageInfo::FPackageInfo
FPackageInfo::FPackageInfo(ULinkerLoad *InLinker)
    : Linker(InLinker), Parent(InLinker ? InLinker->LinkerRoot : 0),
      Guid(InLinker ? InLinker->Summary.Guid : FGuid(0, 0, 0, 0)),
      FileSize(InLinker ? InLinker->Loader->TotalSize() : 0), ObjectBase(INDEX_NONE),
      ObjectCount(INDEX_NONE), NameBase(INDEX_NONE), NameCount(INDEX_NONE), LocalGeneration(0),
      RemoteGeneration(0), PackageFlags(InLinker ? InLinker->Summary.PackageFlags : 0)
{
    if (InLinker && *InLinker->Filename && (InLinker->Summary.PackageFlags & 1))
        URL = *InLinker->Filename;
}

// FClassNetCache::FClassNetCache
FClassNetCache::FClassNetCache(UClass *InClass) : Class(InClass)
{
}

// UObject::BeginLoad
void UObject::BeginLoad()
{
    GObjBeginLoadCount++;
}
