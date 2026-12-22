// versus_config_file_destructor.cpp -- giving up what a configuration file holds
#include "versus_config_cache_sections.h"

// Scaffolding for the link, not part of the unit: destroys files as FConfigCacheIni::Find does.
void Driver_ConfigFiles(FConfigFile *A, FConfigFile *B)
{
    A->~FConfigFile();
    B->~FConfigFile();
}
