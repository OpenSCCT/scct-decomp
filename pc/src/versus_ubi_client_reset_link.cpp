// versus_ubi_client_reset_link.cpp -- what FGameServiceClient::Reset calls, as link context
//
// Never a unit of its own. The function is matched in versus_ubi_client_addresses.cpp as
// FUbiClient::StopAddressService; this is the same body for the class as versus_gameservice.h
// declares it. Both names of the function are invented.
#include "versus_gameservice.h"

// The client as versus_ubi_client.h declares it; FGameServiceClient is the same class.
class FUbiClient {
public:
    void ResetAddressQueries();         // 0x172130
};

void UnkFunc_10b6a7c0();                // 0x26a7c0

// FGameServiceClient::CloseCdKey (0x171ed0): stops the queries for the player's own addresses.
// Nothing in it concerns the CD key.
void FGameServiceClient::CloseCdKey()
{
    if (unk_730)
        unk_730 = 0;
    ((FUbiClient *)this)->ResetAddressQueries();
    if (Connected & 1) {
        UnkFunc_10b6a7c0();
        Connected &= ~1;
    }
}
