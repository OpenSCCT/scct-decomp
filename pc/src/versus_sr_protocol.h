// versus_sr_protocol.h -- the ubi.com reliable protocol: a connection that numbers, repeats and
// acknowledges its packets

#ifndef VERSUS_SR_PROTOCOL_H
#define VERSUS_SR_PROTOCOL_H

#include "versus_srp_endpoint.h"
#include "versus_srp_window.h"

extern "C" long __cdecl time( long* Result );

// guess: the library's trace, which prints nothing in the retail build.
void __cdecl UbiTrace( const char* Format, ... );

// guess: what the protocol's header flags say, from where they are set and tested.
enum {
    SrpHeaderSize = 0xc,
    SrpFlagClose = 0x0001,
    SrpFlagSetup = 0x0002,
    SrpFlagAcknowledge = 0x0004,
    SrpFlagAbort = 0x0008,
    SrpVersion = 0x0040,
    SrpVersionMask = ~0xf03f,
    SrpFlagBase = 0x3000,
    SrpNoSequence = 0xffff
};

// guess: what the first packets tell the other side.
struct SrpSetup {
    unsigned short WindowSize;
    unsigned short ConnectionId;
    unsigned short ChecksumSeed;
    unsigned short MaxPayload;
};

namespace _STL {
    // queue: the first-in, first-out side of a deque.
    template <class T, class C = deque<T> >
    class queue {
    public:
        queue()
            : Items()
        {
        }

        bool empty() const
        {
            return Items.empty();
        }

        size_t size() const
        {
            return Items.size();
        }

        T& front()
        {
            return Items.front();
        }

        void push( const T& Value )
        {
            Items.push_back( Value );
        }

        void pop()
        {
            Items.pop_front();
        }

        C Items;
    };
}

// guess: the same queue with the library's allocator.
template <class T>
class TSrpFifo : public _STL::queue<T>, public virtual ExtAlloc::OverrideAllocOperators {
public:
};

// guess: a queue of bytes. Its members are the library's own, at 0x26fff0 to 0x2702d0.
class SrpDataQueue : public virtual ExtAlloc::OverrideAllocOperators {
public:
    SrpDataQueue();
    virtual ~SrpDataQueue();
    bool Write( const void* Data, int Count );
    bool Read( int Count, void* Data );
    bool Peek( int Count, void* Data );
    void Clear();

    // HasRoom: whether the queue holds no more than it should.
    bool HasRoom() const
    {
        return Used <= Limit;
    }

    void* Blocks;
    int Used;
    int Limit;
};

// guess: a packet the protocol makes itself.
class SrpOwnPacket : public SrpPacket {
public:
    SrpOwnPacket( unsigned int InSize )
        : SrpPacket( InSize )
    {
    }
};

class __virtual_inheritance SRProtocol;

typedef int ( SRProtocol::*SrpWriteHandler )( const void* Data, int Count );
typedef void ( SRProtocol::*SrpActionHandler )();
typedef bool ( SRProtocol::*SrpUpdateHandler )();

// SRProtocol: the class name is the one its destructor prints. The member names are invented.
// The library was built with members packed to four bytes: its handlers lie 12 bytes apart.
class SRProtocol : public SrpConnection {
public:
    enum State {
        Closed = 0,
        Connecting = 2,
        Connected = 4,
        Closing = 5
    };

    SRProtocol();
    virtual ~SRProtocol();
    // Connect: opens a local port and asks the peer for a connection.
    virtual bool Connect( unsigned int Address, unsigned short InPeerPort,
        unsigned short InLocalPort, bool bShared );
    bool Read( void* Data, int Count, bool bPeek );

    int WriteClosed( const void* Data, int Count );
    int WriteConnected( const void* Data, int Count );
    void ShutdownClosed();
    void ShutdownConnected();
    void AbortClosed();
    void AbortConnected();
    bool UpdateClosed();
    bool UpdateConnecting();
    bool UpdateConnected();
    bool UpdateClosing();

    bool SendWaiting();
    void SendDue();
    void SendAcknowledgements();
    bool ReceiveConnected();
    bool ReceiveConnecting();
    bool ReceiveClosing();
    bool AcceptSetup( SrpPacket* Packet );
    void KeepAlive();
    void ReceiveClose( SrpPacket* Packet );
    void SendClose();
    void EnterClosing();
    void Reset();
    void EnterConnected();
    bool EnterConnecting();

    // BreakOff: ends the connection the way its state says.
    void BreakOff()
    {
        ( this->*Abort )();
    }

    // UpdateMaxPayload: what a packet holds beside its header.
    void UpdateMaxPayload()
    {
        LocalMaxPayload = LocalPacketSize - SrpHeaderSize;
    }

    // Prepare: fills in what every packet to the peer carries.
    void Prepare( SrpPacket* Packet, unsigned short Flags, unsigned short Length )
    {
        Packet->SetPeer( PeerAddress, PeerPort, unk_90, Flags );
        Packet->Header->Length = Length;
    }

    // IsValid: whether a packet that came is one of this protocol, whole and unchanged.
    bool IsValid( SrpPacket* Packet )
    {
        return ( Packet->Header->Flags & SrpVersionMask ) == SrpVersion
            && Packet->Size >= SrpHeaderSize && Packet->IsGood( LocalSeed );
    }

    // NextReceived: takes the first packet out of the list of those that came.
    SrpPacket* NextReceived()
    {
        SrpPacket* Packet = Received.front();

        Received.pop_front();
        return Packet;
    }

    // MeasureTrip: works out how long to wait before sending a packet again.
    void MeasureTrip( unsigned int Trip )
    {
        AverageTrip = Trip * 0.1 + AverageTrip * 0.9;
        ResendDelay = (unsigned short)( AverageTrip + AverageTrip );
        if ( ResendDelay > MaxResendDelay ) {
            ResendDelay = MaxResendDelay;
        } else if ( ResendDelay < MinResendDelay ) {
            ResendDelay = MinResendDelay;
        }
    }

    // TakeAcknowledgement: drops the packet that one of the other side acknowledges. Returns
    // whether the packet carries more than that.
    bool TakeAcknowledgement( SrpPacket* Packet )
    {
        if ( Packet->Header->Flags & SrpFlagAcknowledge ) {
            unsigned int SendTime;

            if ( Sent.Remove( Packet->Header->Acknowledged, SendTime ) ) {
                MeasureTrip( time( 0 ) - SendTime );
            }
            if ( Packet->Header->Sequence == SrpNoSequence ) {
                return false;
            }
        }
        return true;
    }

    // TakeReceived: moves data that is in order to the queue it is read from.
    void TakeReceived()
    {
        while ( ReceivedData.HasRoom() ) {
            SrpPacket* Packet;

            if ( !Early.TakeFirst( Packet ) ) {
                break;
            }

            unsigned short Sequence = Packet->Header->Sequence;

            Acknowledgements.push( Sequence );
            ReceivedData.Write( Packet->Data + SrpHeaderSize, Packet->Header->Length );
            delete Packet;
        }
    }

    int CurrentState;
    SrpActionHandler Shutdown;
    SrpActionHandler Abort;
    SrpUpdateHandler Update;
    SrpWriteHandler Write;
    unsigned int ClosingEnd;
    unsigned int ClosingTime;
    unsigned int SilenceTime;
    unsigned int SilenceEnd;
    unsigned int KeepAliveTime;
    unsigned int KeepAliveEnd;
    unsigned int ConnectTime;
    unsigned int ConnectEnd;
    SrpDataQueue ReceivedData;
    SrpDataQueue WaitingData;
    unsigned short LocalWindow;
    unsigned short LocalSeed;
    unsigned short PeerSeed;
    unsigned short LocalPacketSize;
    unsigned short LocalMaxPayload;
    unsigned short PeerPacketSize;
    unsigned short PeerMaxPayload;
    unsigned short PeerWindow;
    unsigned short ResendDelay;
    int unk_1c4;
    double AverageTrip;
    unsigned short MaxResendDelay;
    unsigned short MinResendDelay;
    bool bCloseSent;
    SrpWindow Sent;
    SrpWindow Early;
    TSrpFifo<unsigned short> Acknowledgements;
    int unk_244;
};

#endif
