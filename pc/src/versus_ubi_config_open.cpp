// versus_ubi_config_open.cpp -- where the ubi.com library reads its configuration text
//
// The class name comes from the type information of the image; the other names are invented.

#include "versus_ubi_config_file.h"

// The configuration in use.
extern clConfigFile* ConfigFile;

// OpenConfiguration: reads a configuration text in place of the one in use.
bool __stdcall OpenConfiguration( const char** Text )
{
    delete ConfigFile;
    ConfigFile = new clConfigFile( Text );
    return ConfigFile != 0;
}
