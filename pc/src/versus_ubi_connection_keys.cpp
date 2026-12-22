// versus_ubi_connection_keys.cpp -- the message with which a ubi.com connection sends key data
#include "versus_cl_message.h"

enum {
    UBI_MESSAGE_KEEP_ALIVE = 0x3a,          // guess: sent when nothing was sent for a while
    UBI_MESSAGE_KEYS = 0xdb                 // guess: read off the two uses of this number
};

// The part of clConnectElem that this file uses. The class is named by the type information of
// the image; the names of its members are invented.
class clConnectElem : public virtual ExtAlloc::OverrideAllocOperators {
public:
    void SendKeepAlive();
    void SendKeys( int Step, const char* Bytes, int Size );
    bool Send( unsigned char Type, unsigned char Receiver, unsigned char Priority,
        const clDataList* Data );
    void Queue( clMessage* Message );

    unsigned long LastSent;
    unsigned long KeepAliveTime;
    unsigned char Sender;
    unsigned char Receiver;
    unsigned char unk_12[0x50 - 0x12];
    UbiMessageKeys* Keys;
};

// FAKEMATCH: the original is the connection's update, 0x25d700, which queues this message among
// its other steps. It stands before SendKeys because the compiler numbers the exception states of
// a clDataList differently in the first function of a file that destroys one.
// clConnectElem::SendKeepAlive
void clConnectElem::SendKeepAlive()
{
    clDataList Data;
    clGSMessage* Message = new clGSMessage( Keys, UBI_MESSAGE_KEEP_ALIVE, 0, Sender, Receiver,
        &Data );

    Queue( Message );
    delete Message;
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
