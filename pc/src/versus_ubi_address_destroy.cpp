// versus_ubi_address_destroy.cpp -- the destructor of the ubi.com library's named addresses
#include "versus_ubi_address_map.h"

// DestroyAddress: not part of a unit; it makes the compiler emit the implicit destructor.
void DestroyAddress( LobbyServerAddress* Address )
{
    delete[] Address;
}
