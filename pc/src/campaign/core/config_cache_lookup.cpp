// config_cache_lookup.cpp -- the settings cache once more, for the function that finds the file of a name
//
// Retail has one source for the whole cache. This one leaves out config_file_text.h: the compiler had not seen the
// body of FConfigFile::Read yet when it came to FConfigCacheIni::Find. The function stands in the class.
#include "config_cache_ini.h"

// Makes the cache of the settings, which makes the compiler emit its functions. The name is invented.
FConfigCache *appNewConfigCacheForLookup()
{
    return new(L"FConfigCacheIni") FConfigCacheIni;
}
