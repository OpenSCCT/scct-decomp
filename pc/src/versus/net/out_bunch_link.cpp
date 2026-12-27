// out_bunch_link.cpp -- the constructor of an outgoing bunch, as link context
#include "../build.h"
#include "../../unreal_types.h"
#include "channels.h"

// FOutBunch::FOutBunch
FOutBunch::FOutBunch(UChannel *InChannel, UBOOL bInClose)
:   FBitWriter(InChannel->Connection->MaxPacket - 0x51), Channel(InChannel),
    ChIndex(InChannel->ChIndex), ChType(InChannel->ChType), bOpen(0), bClose((BYTE)bInClose),
    bReliable(0)
{
    if (Channel->NumOutRec >= 128 - 1 + bClose)
        ArIsError = 1;
}
