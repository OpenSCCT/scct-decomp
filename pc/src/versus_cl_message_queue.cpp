// versus_cl_message_queue.cpp -- the queues of messages a connection of the ubi.com library keeps
#include "versus_cl_message_queue.h"

// clRcvElement::clRcvElement
clRcvElement::clRcvElement( unsigned char InKind, unsigned char InPriority, short InId,
    clMessage* InMessage )
{
    Kind = InKind;
    Priority = InPriority;
    Id = InId;
    Message = InMessage;
}

// clRcvMsgQueue::clRcvMsgQueue
clRcvMsgQueue::clRcvMsgQueue()
{
    Total = 0;
}

// clRcvMsgQueue::Insert: puts a message behind the ones of a higher priority. A message that
// may be replaced makes room for a new one of the same kind, priority and number.
bool clRcvMsgQueue::Insert( short Id, clMessage* Message )
{
    clRcvElement* Element = new clRcvElement( Message->MessageKind, Message->Priority, Id,
        Message );
    unsigned char Priority = Message->Priority & UBI_PRIORITY_MASK;
    bool bReplaces = ( Message->Priority & UBI_PRIORITY_REPLACE ) > 0;
    bool bDone = false;
    iterator Position;

    for ( Position = begin(); Position != end() && !bDone; ) {
        clRcvElement* Other = *Position;

        bool bSameKind = Message->MessageKind == Other->Kind;
        bool bSamePriority = Priority == ( Other->Priority & UBI_PRIORITY_MASK );
        bool bSameId = Id == Other->Id;
        bool bReplaceable = ( Other->Priority & UBI_PRIORITY_REPLACE ) > 0;

        if ( bSameKind & bSamePriority & bSameId & bReplaceable ) {
            Position = Erase( Position );
            Total--;
            bDone = true;
        } else {
            ++Position;
        }
    }

    bool bFound = false;

    bDone = false;
    for ( Position = begin(); Position != end() && !bDone; ++Position ) {
        clRcvElement* Other = *Position;
        unsigned char OtherPriority = Other->Priority & UBI_PRIORITY_MASK;
        bool bOtherReplaces = ( Other->Priority & UBI_PRIORITY_REPLACE ) > 0;
        bool bBefore = Priority > OtherPriority;

        if ( !bBefore && Priority == OtherPriority ) {
            bBefore = bReplaces > bOtherReplaces;
            if ( !bBefore && bReplaces == bOtherReplaces ) {
                bBefore = Id > Other->Id;
            }
        }
        if ( bFound ) {
            if ( !bBefore ) {
                insert( Position, Element );
                bDone = true;
            }
        } else if ( bBefore ) {
            bFound = true;
        }
    }
    if ( !bDone ) {
        push_back( Element );
    }
    Total++;
    return true;
}

// clRcvMsgQueue::Append: puts a message at the end.
bool clRcvMsgQueue::Append( clMessage* Message )
{
    clRcvElement* Element = new clRcvElement( Message->MessageKind, Message->Priority, 0,
        Message );

    push_back( Element );
    Total = size();
    return true;
}

// clRcvMsgQueue::Take: unlinks the first message and hands it over.
clMessage* clRcvMsgQueue::Take()
{
    if ( !empty() ) {
        iterator First = begin();
        clMessage* Message = ( *First )->Message;

        ( *First )->Message = 0;
        Erase( First );
        Total--;
        return Message;
    }
    return 0;
}

// clSendElement::clSendElement
clSendElement::clSendElement( unsigned char InKind, unsigned char InPriority, short InId,
    unsigned char* InBytes, int InSize )
{
    Kind = InKind;
    Priority = InPriority;
    Id = InId;
    Bytes = InBytes;
    Size = InSize;
}

// clSendMsgQueue::clSendMsgQueue
clSendMsgQueue::clSendMsgQueue()
{
    Total = 0;
}

// clSendMsgQueue::Insert: puts a message behind the ones of a higher priority. A message that
// may be replaced makes room for a new one of the same kind, priority and number.
bool clSendMsgQueue::Insert( short Id, clMessage* Message )
{
    unsigned Size;
    unsigned char* Bytes = Message->Encode( &Size );
    clSendElement* Element = new clSendElement( Message->MessageKind, Message->Priority, Id,
        Bytes, Size );
    unsigned char Priority = Message->Priority & UBI_PRIORITY_MASK;
    bool bReplaces = ( Message->Priority & UBI_PRIORITY_REPLACE ) > 0;
    bool bDone = false;
    iterator Position;

    for ( Position = begin(); Position != end() && !bDone; ) {
        clSendElement* Other = *Position;

        bool bSameKind = Message->MessageKind == Other->Kind;
        bool bSamePriority = Priority == ( Other->Priority & UBI_PRIORITY_MASK );
        bool bSameId = Id == Other->Id;
        bool bReplaceable = ( Other->Priority & UBI_PRIORITY_REPLACE ) > 0;

        if ( bSameKind & bSamePriority & bSameId & bReplaceable ) {
            Position = Erase( Position );
            Total--;
            bDone = true;
        } else {
            ++Position;
        }
    }

    bool bFound = false;

    bDone = false;
    for ( Position = begin(); Position != end() && !bDone; ++Position ) {
        clSendElement* Other = *Position;
        unsigned char OtherPriority = Other->Priority & UBI_PRIORITY_MASK;
        bool bOtherReplaces = ( Other->Priority & UBI_PRIORITY_REPLACE ) > 0;
        bool bBefore = Priority > OtherPriority;

        if ( !bBefore && Priority == OtherPriority ) {
            bBefore = bReplaces > bOtherReplaces;
            if ( !bBefore && bReplaces == bOtherReplaces ) {
                bBefore = Id >= Other->Id;
            }
        }
        if ( bFound && !bBefore ) {
            insert( Position, Element );
            bDone = true;
        } else if ( bBefore ) {
            bFound = true;
        }
    }
    if ( !bDone ) {
        push_back( Element );
    }
    Total++;
    return true;
}

// clSendMsgQueue::Append: puts a message at the end.
bool clSendMsgQueue::Append( clMessage* Message )
{
    unsigned Size;
    unsigned char* Bytes = Message->Encode( &Size );
    clSendElement* Element = new clSendElement( Message->MessageKind, Message->Priority, 0,
        Bytes, Size );

    push_back( Element );
    Total = size();
    return true;
}

// clSendMsgQueue::RemoveSent: removes the messages whose bytes were sent completely.
bool clSendMsgQueue::RemoveSent( int SentSize )
{
    int Removed = 0;
    iterator Position = begin();

    while ( Position != end() && Removed <= SentSize ) {
        Removed += ( *Position )->Size;
        if ( Removed <= SentSize ) {
            Position = Erase( Position );
            Total--;
        }
    }
    return true;
}
