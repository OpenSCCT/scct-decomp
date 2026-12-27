// sr_protocol.h -- the ubi.com reliable protocol: a connection that numbers, repeats and
// acknowledges its packets

#ifndef CAMPAIGN_UBI_SR_PROTOCOL_H
#define CAMPAIGN_UBI_SR_PROTOCOL_H

#include "fifo.h"
#include "srp_endpoint.h"
#include "srp_window.h"
#include "../lib/stlport/stlport_tree.h"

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

// guess: a packet the protocol makes itself.
class clSRPSegment : public clSegment {
public:
    clSRPSegment( unsigned int InSize )
        : clSegment( InSize )
    {
    }
};

class __virtual_inheritance clSRProtocol;

typedef int ( clSRProtocol::*SrpWriteHandler )( const void* Data, int Count );
typedef void ( clSRProtocol::*SrpActionHandler )();
typedef bool ( clSRProtocol::*SrpUpdateHandler )();

// clSRProtocol: the class name is the one its destructor prints. The member names are invented.
// The library was built with members packed to four bytes: its handlers lie 12 bytes apart.
class clSRProtocol : public clBasicProtocol {
public:
    enum State {
        Closed = 0,
        Listening = 1,
        Connecting = 2,
        Accepting = 3,
        Connected = 4,
        Closing = 5
    };

    clSRProtocol();
    virtual ~clSRProtocol();

    // guess: what a client or a server does; the protocol alone refuses each.
    virtual bool Connect( unsigned int Address, unsigned short InPeerPort,
        unsigned short InLocalPort, bool bShared );
    virtual bool Listen( const char* Address, unsigned short InPort );
    virtual bool Listen( unsigned short InPort );
    virtual clSRProtocol* Accept();

    bool Read( void* Data, int Count, bool bPeek );

    bool SetMaxResendDelay( unsigned int Delay );
    bool SetMinResendDelay( unsigned int Delay );
    void SetWaitingLimit( int Size );
    void SetReceivedLimit( int Size );

    int WriteClosed( const void* Data, int Count );
    int WriteConnected( const void* Data, int Count );
    void ShutdownClosed();
    void ShutdownConnected();
    void AbortClosed();
    void AbortConnected();
    bool UpdateClosed();
    bool UpdateConnecting();
    bool UpdateAccepting();
    bool UpdateConnected();
    bool UpdateClosing();

    bool SendWaiting();
    void SendDue();
    void SendAcknowledgements();
    bool ReceiveConnected();
    bool ReceiveConnecting();
    bool ReceiveAccepting();
    bool ReceiveClosing();
    bool AcceptSetup( clSegment* Packet );
    void KeepAlive();
    void ReceiveClose( clSegment* Packet );
    void SendClose();
    void EnterClosing();
    void Reset();
    void EnterConnected();
    bool EnterConnecting();
    bool EnterAccepting();
    void EnterListening();
    bool IsIdle();
    bool AnswerSetup( clSegment* Packet, SrpSetup* Setup );

    // BreakOff: ends the connection the way its state says.
    void BreakOff()
    {
        ( this->*Abort )();
    }

    // ChooseSeed: gives the sums of the packets another start in every connection.
    void ChooseSeed()
    {
        LocalSeed = (unsigned short)( time( 0 ) + (unsigned int)&LocalSeed );
    }

    // UpdateMaxPayload: what a packet holds beside its header.
    void UpdateMaxPayload()
    {
        LocalMaxPayload = LocalPacketSize - SrpHeaderSize;
    }

    // Prepare: fills in what every packet to the peer carries.
    void Prepare( clSegment* Packet, unsigned short Flags, unsigned short Length )
    {
        Packet->SetPeer( PeerAddress, PeerPort, PeerId, Flags );
        Packet->Header->Length = Length;
    }

    // IsValid: whether a packet that came is one of this protocol, whole and unchanged.
    bool IsValid( clSegment* Packet )
    {
        return ( Packet->Header->Flags & SrpVersionMask ) == SrpVersion
            && Packet->Size >= SrpHeaderSize && Packet->IsGood( LocalSeed );
    }

    // NextReceived: takes the first packet out of the list of those that came.
    clSegment* NextReceived()
    {
        clSegment* Packet = Received.front();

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
    bool TakeAcknowledgement( clSegment* Packet )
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
            clSegment* Packet;

            if ( !Early.TakeFirst( Packet ) ) {
                break;
            }

            unsigned short Sequence = Packet->Header->Sequence;

            Acknowledgements.push( Sequence );
            ReceivedData.Write( (const char*)( Packet->Data + SrpHeaderSize ),
                Packet->Header->Length );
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
    clFifo ReceivedData;
    clFifo WaitingData;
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

// clSRPClient: the side that asks for a connection.
class clSRPClient : public clSRProtocol {
public:
    clSRPClient()
    {
    }

    virtual ~clSRPClient();

    // Connect: opens a local port and asks the peer for a connection.
    virtual bool Connect( unsigned int Address, unsigned short InPeerPort,
        unsigned short InLocalPort, bool bShared );
};

// clSRPServer: waits on a port and makes a protocol object for everyone who asks.
class clSRPServer : public clSRProtocol {
public:
    clSRPServer()
    {
    }

    virtual ~clSRPServer();
    virtual bool Listen( unsigned short InPort );
    virtual bool Listen( const char* Address, unsigned short InPort );
    virtual clSRProtocol* Accept();

    clSRProtocol* TakeConnected();
    bool ReceiveRequests();
    bool TakeRequest( clSegment* Packet );

    typedef ExtAlloc::map<unsigned short, clSRProtocol*> ProtocolMap;

    ProtocolMap Pending;                    // by their numbers, until the setup is over
};

#endif
