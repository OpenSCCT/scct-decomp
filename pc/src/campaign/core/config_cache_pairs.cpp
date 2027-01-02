// config_cache_pairs.cpp -- the pairs of the three kinds of maps of the settings cache
//
// Retail emits these functions with the cache. Here they are instantiated by name, or used once.
#include "config_pair_views.h"

template struct TMapBase<FString, FString>::TPair;
template struct TMapBase<FString, FConfigSection>::TPair;
template struct TMapBase<FString, FConfigFile>::TPair;
template class TMapBase<FString, FConfigFile>;

// Makes an empty settings file at a place. It is here for the constructor alone, the name is invented.
void MakeSettingsFile(void *Place)
{
    new (Place) FConfigFile;
}

// Copies a key and its value to a place. It is here for the copy constructor alone, the name is invented.
void CopySetting(void *Place, const TMapBase<FString, FString>::TPair &Setting)
{
    new (Place) TMapBase<FString, FString>::TPair(Setting);
}

// Copies the name of a section and its values to a place. It is here for the copy constructor alone, the name is
// invented.
void CopySection(void *Place, const TMapBase<FString, FConfigSection>::TPair &Section)
{
    new (Place) TMapBase<FString, FConfigSection>::TPair(Section);
}
