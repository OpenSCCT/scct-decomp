// config_file_destructor.cpp -- giving up what a configuration file holds
#include "config_cache_sections.h"

// Scaffolding for the link, not part of the units.
void Driver_ConfigFiles(FConfigFile *A, FConfigFile *B)
{
    A->~FConfigFile();
    B->~FConfigFile();
}
