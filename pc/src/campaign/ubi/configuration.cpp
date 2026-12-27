// configuration.cpp -- the settings the ubi.com library reads its server addresses from

#include "config_file.h"

#include <stdio.h>
#include <string.h>

// The class name comes from the type information of the image; the other names are invented.

// OpenConfiguration: reads a configuration file in place of the one in use.
bool __stdcall OpenConfiguration( const char* FileName )
{
    delete ConfigFile;
    ConfigFile = new clConfigFile( FileName );
    return ConfigFile != 0;
}

// OpenConfiguration: reads a configuration text in place of the one in use.
bool __stdcall OpenConfiguration( const char** Text )
{
    delete ConfigFile;
    ConfigFile = new clConfigFile( Text );
    return ConfigFile != 0;
}

// ReadServerAddress: formats the address and port key names of one server kind and index, then reads both
// values. Returns false when no configuration is loaded or the address is missing.
bool __stdcall ReadServerAddress(int Kind, int Index, char *Address, unsigned short *Port)
{
    char AddressKey[129];
    char PortKey[129];

    if (ConfigFile == 0) {
        return false;
    }
    memset(AddressKey, 0, sizeof(AddressKey));
    memset(PortKey, 0, sizeof(PortKey));
    *Port = 0;
    switch (Kind) {
    case 0:
        _snprintf(AddressKey, 128, "RouterIP%d", Index);
        _snprintf(PortKey, 128, "RouterPort%d", Index);
        break;
    case 1:
        _snprintf(AddressKey, 128, "CDKeyServerIP%d", Index);
        _snprintf(PortKey, 128, "CDKeyServerPort%d", Index);
        break;
    case 2:
        _snprintf(AddressKey, 128, "ProxyIP%d", Index);
        _snprintf(PortKey, 128, "ProxyPort%d", Index);
        break;
    case 3:
        _snprintf(AddressKey, 128, "NATServerIP%d", Index);
        _snprintf(PortKey, 128, "NATServerPort%d", Index);
        break;
    case 4:
        _snprintf(AddressKey, 128, "IRCIP%d", Index);
        _snprintf(PortKey, 128, "IRCPort%d", Index);
        break;
    default:
        return false;
    }
    if (!ConfigFile->GetText("Servers", AddressKey, GUbiEmptyText, Address, 129)) {
        return false;
    }
    *Port = ConfigFile->GetNumber("Servers", PortKey, 0);
    return true;
}

// GetConfigurationText: the text of a value; false when no configuration is loaded.
bool __stdcall GetConfigurationText(
    const char* Section, const char* Key, const char* Default, char* Text, int Size )
{
    if ( ConfigFile == 0 ) {
        return false;
    }
    return ConfigFile->GetText( Section, Key, Default, Text, Size );
}

// GetConfigurationNumber: the same for a number.
int __stdcall GetConfigurationNumber( const char* Section, const char* Key, int Default )
{
    if ( ConfigFile == 0 ) {
        return 0;
    }
    return ConfigFile->GetNumber( Section, Key, Default );
}

// CloseConfiguration
void CloseConfiguration()
{
    if ( ConfigFile != 0 ) {
        delete ConfigFile;
        ConfigFile = 0;
    }
}
