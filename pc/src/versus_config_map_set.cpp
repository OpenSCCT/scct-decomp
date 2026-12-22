// versus_config_map_set.cpp -- set a section of a configuration file's map
#include "versus_config_maps.h"

// TMapBase<FString, FConfigSection>::Set
template FConfigSection &TMapBase<FString, FConfigSection>::Set(const TCHAR *InKey,
    const FConfigSection &InValue);

// Scaffolding for the link, not part of the unit.
void Driver_Set(FConfigFile *File, const TCHAR *Key, const FConfigSection &Value)
{
    File->Set(Key, Value);
    File[1].Set(Key + 1, Value);
}
