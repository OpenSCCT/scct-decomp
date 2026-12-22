// versus_linker_load_members.cpp -- the package loader's virtual members that call no
// link-time convention
#include "versus_linker_tables.h"

// ULinkerLoad::Serialize
void ULinkerLoad::Serialize(FArchive &Ar)
{
    ULinker::Serialize(Ar);
    Ar.CountBytes(LazyLoaders.ArrayNum * sizeof(LazyLoaders(0)),
                  LazyLoaders.ArrayMax * sizeof(LazyLoaders(0)));
}

// ULinkerLoad::AttachLazyLoader
void ULinkerLoad::AttachLazyLoader(FLazyLoader *LazyLoader)
{
    INT Index = LazyLoaders.Add();
    LazyLoaders(Index) = LazyLoader;
    LazyLoader->SavedAr = this;
    LazyLoader->SavedPos = Tell();
}
