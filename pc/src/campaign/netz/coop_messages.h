// coop_messages.h -- the messages that the two games of a co-op session send each other. The names are invented.
#ifndef CAMPAIGN_NETZ_COOP_MESSAGES_H
#define CAMPAIGN_NETZ_COOP_MESSAGES_H

#include "../../unreal_types.h"

UBOOL IsCoopSessionRunning();                       // 0x5d1c0
void SendCoopMessage(INT Message, void *Data);      // 0x5e000, the byte count of Data is in a table by Message

#endif // CAMPAIGN_NETZ_COOP_MESSAGES_H
