// versus_config_cache_exit.cpp -- the configuration cache writes and forgets all its files
#include "versus_config_cache_sections.h"

// FConfigCacheIni's slot 15, between Init and Dump.
void FConfigCacheIni::Virtual15()
{
    Flush(1, 0);
}
