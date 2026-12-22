// versus_cl_message_queue.h -- the queues of messages a connection of the ubi.com library keeps
//
// clRcvMsgQueue, clSendMsgQueue, clRcvElement and clSendElement, with their base classes, are
// named by the type information of the image. The names of the members are invented.

#ifndef VERSUS_CL_MESSAGE_QUEUE_H
#define VERSUS_CL_MESSAGE_QUEUE_H

#include "versus_cl_message.h"

// clRcvElement: a message that was received.
class clRcvElement : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clRcvElement( unsigned char InKind, unsigned char InPriority, short InId,
        clMessage* InMessage );
    ~clRcvElement();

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

    unsigned char Kind;
    unsigned char Priority;                 // as in clMessage
    short Id;
    unsigned char* Bytes;
    int Size;
};

// clRcvMsgQueue
class clRcvMsgQueue : public clPointerList<clRcvElement*> {
public:
    clRcvMsgQueue();
    virtual ~clRcvMsgQueue();

    bool Insert( short Id, clMessage* Message );
    bool Append( clMessage* Message );
    clMessage* Take();

    short Total;
};

// clSendMsgQueue
class clSendMsgQueue : public clPointerList<clSendElement*> {
public:
    clSendMsgQueue();
    virtual ~clSendMsgQueue();

    bool Insert( short Id, clMessage* Message );
    bool Append( clMessage* Message );
    unsigned char* Gather( int MaxSize, int* GatheredSize );
    bool RemoveSent( int SentSize );

    short Total;
};

#endif
