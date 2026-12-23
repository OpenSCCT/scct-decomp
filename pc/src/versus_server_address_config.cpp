// versus_server_address_config.cpp -- reads one configured ubi.com server address, at file
// offset 0x2704d0 (VA 0x10b704d0).
//
// The key names are the strings the function formats. The function, class, global and
// parameter names are invented; the buffer sizes and the __stdcall convention are the
// binary's.
#include "versus_build.h"
#include "versus_ubi_empty_text.h"
#include <stdio.h>
#include <string.h>

class UnkType_10b74810
{
public:
    bool GetText(const char *Section, const char *Key, const char *Default, char *Text,
                 int Size);
    unsigned short GetNumber(const char *Section, const char *Key, int Default);
};

extern UnkType_10b74810 *unk_10c7503c;

// Unk_10b704d0
// Formats the address and port key names of one server kind and index, then reads both
// values. Returns false when no configuration is loaded or the address is missing.
bool __stdcall Unk_10b704d0(int Kind, int Index, char *Address, unsigned short *Port)
{
    char AddressKey[129];
    char PortKey[129];

    if (unk_10c7503c == 0) {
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
    if (!unk_10c7503c->GetText("Servers", AddressKey, GUbiEmptyText, Address, 129)) {
        return false;
    }
    *Port = unk_10c7503c->GetNumber("Servers", PortKey, 0);
    return true;
}
