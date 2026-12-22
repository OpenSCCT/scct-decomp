// versus_config_map_dump.cpp -- log how full a configuration map's hash table is
#include "versus_config_maps.h"

// TMapBase<FString, FConfigFile>::Dump
template void FConfigFileMap::Dump(FOutputDevice &Out);

// Scaffolding for the link, not part of the unit.
void Driver_Dump(FConfigFileMap *Map, FOutputDevice &Out)
{
    Map->Dump(Out);
    Map[1].Dump(Out);
}
