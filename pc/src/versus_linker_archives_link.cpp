// versus_linker_archives_link.cpp -- letting go of a package's lazy loaders, linked in as context
//
// Not a unit. The body is that of the unit recorded at 0x59730. noinline stands for the callers this
// link does not have.
#include "versus_linker_tables.h"

// ULinkerLoad::DetachAllLazyLoaders
__declspec(noinline) void ULinkerLoad::DetachAllLazyLoaders(UBOOL Load)
{
    for (INT i = 0; i < LazyLoaders.Num(); i++) {
        FLazyLoader *LazyLoader = LazyLoaders(i);
        if (Load)
            LazyLoader->Load();
        LazyLoader->SavedAr = 0;
        LazyLoader->SavedPos = 0;
    }
    LazyLoaders.ArrayNum = 0;
    if (LazyLoaders.Data) {
        GMalloc->Free(LazyLoaders.Data);
        LazyLoaders.Data = 0;
        LazyLoaders.ArrayMax = 0;
    }
}

// Scaffolding for the link: the other caller, UObject::ResetLoaders.
void Driver_LazyLoaders(ULinkerLoad *Linker, UBOOL Load)
{
    Linker->DetachAllLazyLoaders(Load);
}
