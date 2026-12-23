// ubi_client_address_callbacks.cpp -- what the address service's library calls
//
// Names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client_addresses.h"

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
