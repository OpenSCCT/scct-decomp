// versus_ubi_client_address_callbacks.cpp -- what the address service's library calls
//
// Names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_addresses.h"

// AddressAnswer: a query has its answer, or has failed.
void __stdcall AddressAnswer(BYTE Handle, INT Result, const INT *Slot, const FUbiMappedAddress *Address)
{
    GUbiClient->AddressAnswered(Handle, Result, Slot, Address);
}

// SendAddressPacket: sends one of the library's packets from the socket the query is about.
void __stdcall SendAddressPacket(INT A, const INT *Slot, const void *Data, INT Size,
    const FUbiMappedAddress *Address)
{
    if (Slot) {
        INT Spare = *Slot;
        in_addr To;
        To.s_addr = htonl(Address->Address);
        SendGamePacket(Data, Size, To, htons(Address->Port), Spare);
    }
}
