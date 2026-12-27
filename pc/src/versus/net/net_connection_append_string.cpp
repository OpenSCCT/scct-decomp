// net_connection_append_string.cpp -- voice data that waits for the next packet of a connection
#include "net_connection.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

// UNetConnection::SendVoice queues voice data with its length in front. Returns the room left.
INT UNetConnection::SendVoice(const void *Data, INT Count)
{
    if (Count <= 255 && MAX_VOICE_DATA - VoiceCount >= Count + 1) {
        BYTE *Dest = &VoiceData[VoiceCount];
        *Dest = (BYTE)Count;
        appMemcpy(Dest + 1, Data, Count);
        VoiceCount += Count + 1;
        OutVoiceRate += Count;
    }
    return MAX_VOICE_DATA - VoiceCount;
}

// Scaffolding for the link, not part of the unit.
INT Driver_SendVoice(UNetConnection *Connection, const void *Data, INT Count)
{
    return Connection->SendVoice(Data, Count);
}
