// versus_config_map_rehash.cpp -- rebuild the hash table of the configuration cache's maps
#include "versus_config_maps.h"

// TMapBase<FString, FString>::Rehash
template void FStringMap::Rehash();
// TMapBase<FString, FConfigSection>::Rehash
template void TMapBase<FString, FConfigSection>::Rehash();
// TMapBase<FString, FConfigFile>::Rehash
template void FConfigFileMap::Rehash();

// Scaffolding for the link, not part of the unit.
void Driver_Rehash(FStringMap *A, FConfigFile *B, FConfigFileMap *C)
{
    A->Rehash();
    B->Rehash();
    C->Rehash();
}
