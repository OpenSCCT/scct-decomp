// versus_ubi_client_reset_link.cpp -- what FGameServiceClient::Reset calls, as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls. The body here is not the original one: it only reads what that one reads.
#include "versus_gameservice.h"

// FGameServiceClient::CloseCdKey (0x171ed0)
void FGameServiceClient::CloseCdKey()
{
    if (Connected & 1) {
        UnkFunc_10b3c930();
        Connected &= ~1;
    }
    unk_6a8 = 0;
}
