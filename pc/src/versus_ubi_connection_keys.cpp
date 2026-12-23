// versus_ubi_connection_keys.cpp -- the message with which a ubi.com connection sends key data
#include "versus_ubi_connect_elem.h"

enum {
    UBI_MESSAGE_KEEP_ALIVE = 0x3a,          // guess: sent when nothing was sent for a while
    UBI_MESSAGE_KEYS = 0xdb                 // guess: read off the two uses of this number
};

// FAKEMATCH: the original is an earlier function of clConnectElem that owns clDataLists. The
// compiler numbers the exception states of a clDataList differently in the first function of a
// file that destroys one. This empty one takes that place. No unit is recorded from it.
void UseDataLists()
{
    clDataList First;
    clDataList Second;
}

// clConnectElem::SendKeys: sends one step of the key exchange with its bytes.
void clConnectElem::SendKeys( int Step, const char* Bytes, int Size )
{
    clDataList Message;
    clDataList Body;
    int Version = 1;

    Message.Add( Version );
    Body.Add( Step );
    Body.Add( Size );
    Body.Add( Bytes, Size );
    Message.Add( Body );
    Send( UBI_MESSAGE_KEYS, 8, 2, &Message );
}
