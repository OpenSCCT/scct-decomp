// cl_message_queue.h -- the queues of messages a connection of the ubi.com library keeps
//
// clRcvMsgQueue, clSendMsgQueue, clRcvElement and clSendElement, with their base classes, are
// named by the type information of the image. The names of the members are invented.

#ifndef CAMPAIGN_UBI_CL_MESSAGE_QUEUE_H
#define CAMPAIGN_UBI_CL_MESSAGE_QUEUE_H

#include "cl_message.h"

// PrintData: writes the list that a block of bytes holds to the console.
void __stdcall PrintData( const void* Bytes, unsigned Size );

// clRcvElement: a message that was received.
class clRcvElement : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clRcvElement( unsigned char InKind, unsigned char InPriority, short InId,
        clMessage* InMessage );
    ~clRcvElement();
    void Print();

    unsigned char Kind;
    unsigned char Priority;                 // as in clMessage
    short Id;
    clMessage* Message;
};

// clSendElement: the bytes of a message that waits to be sent.
class clSendElement : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clSendElement( unsigned char InKind, unsigned char InPriority, short InId,
        unsigned char* InBytes, int InSize );
    ~clSendElement();
    void Print();

    unsigned char Kind;
    unsigned char Priority;                 // as in clMessage
    short Id;
    unsigned char* Bytes;
    int Size;
};

// clRcvMsgQueue: the messages that arrived. The compiler makes its destructor, as the bytes of
// ~clConnectElem ask for.
class clRcvMsgQueue : public clPointerList<clRcvElement*> {
public:
    clRcvMsgQueue();

    bool Insert( short Id, clMessage* Message );
    bool Append( clMessage* Message );
    clMessage* Take();
    void Print();

    short Total;
};

// clSendMsgQueue: the messages that wait to be sent.
class clSendMsgQueue : public clPointerList<clSendElement*> {
public:
    clSendMsgQueue();

    bool Insert( short Id, clMessage* Message );
    bool Append( clMessage* Message );
    unsigned char* Gather( int MaxSize, int* GatheredSize );
    bool RemoveSent( int SentSize );
    void Print();

    short Total;
};

#endif
