// config_map_shortening.cpp -- the map of the sections of a settings file gets a shorter table
//
// The names are those of config_maps.h.
#include "config_maps.h"
#include "config_cache_ini.h"

// TMapBase<FString, FConfigSection>::Relax: halves the table while it is too long for the pairs, then makes it anew.
template void TMapBase<FString, FConfigSection>::Relax();
