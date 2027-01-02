// config_cache_ini.cpp -- the settings cache of the launcher, whose functions stand in the class
#include "config_file_text.h"

// Makes the cache of the settings. The launcher hands it to the engine's start. The name is invented.
FConfigCache *appNewConfigCache()
{
    return new(L"FConfigCacheIni") FConfigCacheIni;
}
