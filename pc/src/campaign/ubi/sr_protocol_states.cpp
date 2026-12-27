// sr_protocol_states.cpp -- the states of the ubi.com reliable protocol: what each sends, takes in
// and gives up on

#include "sr_protocol.h"

// clSRProtocol::clSRProtocol: sets the times, in seconds, and the sizes the protocol begins with.
clSRProtocol::clSRProtocol()
    : ClosingTime( 60 )
    , SilenceTime( 300 )
    , KeepAliveTime( 55 )
    , ConnectTime( 15 )
    , LocalWindow( 10 )
    , LocalPacketSize( 0x224 )
    , AverageTrip( 5.0 )
    , MaxResendDelay( 24 )
    , MinResendDelay( 2 )
    , bCloseSent( false )
{
    UpdateMaxPayload();
    ResendDelay = MaxResendDelay;
    ChooseSeed();
    Reset();
    WaitingData.Limit = 500;
}

// clSRProtocol::Read: gives out received bytes, if that many are there.
bool clSRProtocol::Read( void* Data, int Count, bool bPeek )
{
    if ( Count > ReceivedData.Used ) {
        return false;
    }
    if ( bPeek ) {
        return ReceivedData.Peek( Count, (char*)Data );
    }
    return ReceivedData.Read( Count, (char*)Data );
}

// clSRProtocol::SetMaxResendDelay: false when the shortest delay is longer.
bool clSRProtocol::SetMaxResendDelay( unsigned int Delay )
{
    if ( Delay < MinResendDelay ) {
        return false;
    }
    MaxResendDelay = Delay;
    return true;
}

// clSRProtocol::SetMinResendDelay: false when the longest delay is shorter.
bool clSRProtocol::SetMinResendDelay( unsigned int Delay )
{
    if ( Delay > MaxResendDelay ) {
        return false;
    }
    MinResendDelay = Delay;
    return true;
}

// clSRProtocol::SetWaitingLimit
void clSRProtocol::SetWaitingLimit( int Size )
{
    WaitingData.Limit = Size;
}

// clSRProtocol::SetReceivedLimit
void clSRProtocol::SetReceivedLimit( int Size )
{
    ReceivedData.Limit = Size;
}

// clSRProtocol::WriteConnected: keeps data to be sent, all of it or nothing.
int clSRProtocol::WriteConnected( const void* Data, int Count )
{
    return WaitingData.Write( (const char*)Data, Count ) ? Count : 0;
}

// clSRProtocol::WriteClosed: a closed protocol takes no data.
int clSRProtocol::WriteClosed( const void* Data, int Count )
{
    return 0;
}

// clSRProtocol::Accept: a protocol that is no server accepts nobody.
clSRProtocol* clSRProtocol::Accept()
{
    return 0;
}

// clSRProtocol::UpdateConnected
bool clSRProtocol::UpdateConnected()
{
    ReceiveConnected();
    SendWaiting();
    return true;
}

// clSRProtocol::UpdateClosed
bool clSRProtocol::UpdateClosed()
{
    return false;
}

// clSRProtocol::UpdateConnecting: gives up when no answer came in time.
bool clSRProtocol::UpdateConnecting()
{
    if ( (unsigned int)time( 0 ) > ConnectEnd ) {
        ( this->*Abort )();
        return false;
    }
    ReceiveConnecting();
    return true;
}

// clSRProtocol::UpdateAccepting: sends the answer until the other side knows it.
bool clSRProtocol::UpdateAccepting()
{
    if ( (unsigned int)time( 0 ) > ConnectEnd ) {
        ( this->*Abort )();
        return false;
    }
    SendWaiting();
    ReceiveAccepting();
    return true;
}

// clSRProtocol::UpdateClosing: sends and receives until the time to close is over.
bool clSRProtocol::UpdateClosing()
{
    if ( (unsigned int)time( 0 ) > ClosingEnd ) {
        Reset();
        return false;
    }
    if ( ReceiveClosing() ) {
        SendWaiting();
    }
    return true;
}

// clSRProtocol::SendWaiting: packs waiting data while the window has room, then sends.
bool clSRProtocol::SendWaiting()
{
    while ( true ) {
        int Length = WaitingData.Used;

        if ( Length == 0 ) {
            break;
        }
        if ( Sent.IsFull() ) {
            break;
        }
        if ( Length > PeerMaxPayload ) {
            Length = PeerMaxPayload;
        }

        clSRPSegment* Packet = new clSRPSegment( PeerPacketSize );

        if ( Packet == 0 ) {
            break;
        }
        WaitingData.Read( Length, (char*)( Packet->Data + SrpHeaderSize ) );
        Prepare( Packet, SrpFlagBase | SrpVersion, Length );
        Sent.Add( Packet );
    }
    SendDue();
    SendAcknowledgements();
    return true;
}

// clSRProtocol::SendAcknowledgements: sends what no other packet carried.
void clSRProtocol::SendAcknowledgements()
{
    while ( Acknowledgements.size() != 0 ) {
        clSRPSegment* Packet = new clSRPSegment( SrpHeaderSize );

        if ( Packet == 0 ) {
            break;
        }
        Packet->SetPeer( PeerAddress, PeerPort, PeerId, SrpFlagBase | SrpVersion );
        Packet->Header->SetLength( 0 );
        Packet->Header->Acknowledge( Acknowledgements.front() );
        Packet->Header->SetSequence( SrpNoSequence );
        Packet->Header->SetChecksum( Packet->Checksum( PeerSeed ) );
        if ( !Endpoint->Send( Packet ) ) {
            delete Packet;
            break;
        }
        Acknowledgements.pop();
        delete Packet;
    }
}

// clSRProtocol::ReceiveConnected: takes every packet that came, then the data now in order.
bool clSRProtocol::ReceiveConnected()
{
    Endpoint->Receive();
    KeepAlive();
    while ( !Received.empty() ) {
        clSegment* Packet = NextReceived();

        if ( IsValid( Packet ) ) {
            if ( Packet->Header->Flags & SrpFlagAcknowledge ) {
                unsigned int SendTime;

                if ( Sent.Remove( Packet->Header->Acknowledged, SendTime ) ) {
                    MeasureTrip( time( 0 ) - SendTime );
                }
                if ( Packet->Header->Sequence == SrpNoSequence ) {
                    goto Drop;
                }
            }
            if ( Packet->Header->Flags & SrpFlagClose ) {
                ReceiveClose( Packet );
            }
            if ( Early.Contains( Packet->Header->Sequence ) ) {
                Early.Put( Packet->Header->Sequence, Packet );
                continue;
            }
        }
Drop:
        delete Packet;
    }
    TakeReceived();
    return true;
}

// clSRProtocol::ReceiveConnecting: the same while the answer to the first packet is awaited.
bool clSRProtocol::ReceiveConnecting()
{
    Endpoint->Receive();
    while ( !Received.empty() ) {
        clSegment* Packet = NextReceived();

        if ( IsValid( Packet ) ) {
            if ( Packet->Header->Flags & SrpFlagSetup ) {
                if ( CurrentState == Connecting ) {
                    AcceptSetup( Packet );
                }
                Packet->Header->Length = 0;
            }
            if ( Packet->Header->Flags & SrpFlagAcknowledge ) {
                unsigned int SendTime;

                if ( Sent.Remove( Packet->Header->Acknowledged, SendTime ) ) {
                    MeasureTrip( time( 0 ) - SendTime );
                }
                if ( Packet->Header->Sequence == SrpNoSequence ) {
                    goto Drop;
                }
            }
            if ( Packet->Header->Flags & SrpFlagClose ) {
                ReceiveClose( Packet );
            }
            if ( Early.Contains( Packet->Header->Sequence ) ) {
                Early.Put( Packet->Header->Sequence, Packet );
                continue;
            }
        }
Drop:
        delete Packet;
    }
    TakeReceived();
    return true;
}

// clSRProtocol::ReceiveClosing: the same while the last packets are under way.
bool clSRProtocol::ReceiveClosing()
{
    Endpoint->Receive();
    while ( !Received.empty() ) {
        clSegment* Packet = NextReceived();

        if ( IsValid( Packet ) ) {
            if ( Packet->Header->Flags & SrpFlagAcknowledge ) {
                unsigned int SendTime;
                bool bClose;

                if ( Sent.Remove( Packet->Header->Acknowledged, SendTime, bClose ) ) {
                    if ( bClose && !bCloseSent ) {
                        ( this->*Abort )();
                    }
                    MeasureTrip( time( 0 ) - SendTime );
                }
            }
            if ( Packet->Header->Flags & SrpFlagClose ) {
                if ( bCloseSent ) {
                    ClosingEnd = time( 0 ) + MaxResendDelay * 2;
                    bCloseSent = false;
                } else {
                    EnterClosing();
                    ClosingEnd = 0;
                }
            }
            if ( Early.Keep( Packet ) ) {
                continue;
            }
        }
        delete Packet;
    }
    TakeReceived();
    return true;
}

// clSRProtocol::AcceptSetup: takes the other side's settings from its answer.
bool clSRProtocol::AcceptSetup( clSegment* Packet )
{
    if ( !( Packet->Header->Flags & SrpFlagAcknowledge ) ) {
        return false;
    }

    SrpSetup* Setup = (SrpSetup*)( Packet->Data + SrpHeaderSize );

    PeerId = Setup->ConnectionId;
    PeerSeed = Setup->ChecksumSeed;
    PeerWindow = Setup->WindowSize;
    PeerPort = Packet->Port;
    PeerMaxPayload = Setup->MaxPayload;
    PeerPacketSize = PeerMaxPayload + SrpHeaderSize;
    Sent.SetSendSize( LocalWindow );
    Early.SetReceiveSize( PeerWindow );
    if ( !Endpoint->SetBufferSize( PeerPacketSize ) ) {
        return false;
    }
    EnterConnected();
    return true;
}

// clSRProtocol::KeepAlive: gives up a silent connection, or sends an empty packet to keep it.
void clSRProtocol::KeepAlive()
{
    unsigned int Now = time( 0 );

    if ( !Received.empty() ) {
        SilenceEnd = Now + SilenceTime;
        KeepAliveEnd = Now + KeepAliveTime;
        return;
    }
    if ( Now > KeepAliveEnd ) {
        if ( Now > SilenceEnd ) {
            ( this->*Abort )();
            return;
        }
        KeepAliveEnd = Now + KeepAliveTime;
        if ( Sent.Count == 0 ) {
            clSRPSegment* Packet = new clSRPSegment( SrpHeaderSize );

            if ( Packet ) {
                Prepare( Packet, SrpFlagBase | SrpVersion, 0 );
                Sent.Add( Packet );
            }
        }
    }
}

// clSRProtocol::ShutdownClosed
void clSRProtocol::ShutdownClosed()
{
}

// clSRProtocol::ShutdownConnected: begins to close, still sending what waits.
void clSRProtocol::ShutdownConnected()
{
    EnterClosing();
    bCloseSent = true;
    SendClose();
}

// clSRProtocol::AbortConnected: tells the other side three times and does not wait.
void clSRProtocol::AbortConnected()
{
    clSRPSegment* Packet = new clSRPSegment( SrpHeaderSize );

    if ( Packet ) {
        Prepare( Packet, SrpFlagBase | SrpVersion | SrpFlagAbort | SrpFlagClose, 0 );
        Packet->Header->Sequence = SrpNoSequence;
        Packet->Seal( PeerSeed );
        for ( int Count = 0; Count < 3; ++Count ) {
            Endpoint->Send( Packet );
        }
        delete Packet;
        EnterClosing();
        ClosingEnd = 0;
    }
}

// clSRProtocol::ReceiveClose: the other side closes; one that answers ends the wait.
void clSRProtocol::ReceiveClose( clSegment* Packet )
{
    if ( Packet->Header->Flags & SrpFlagAbort ) {
        EnterClosing();
        ClosingEnd = 0;
    } else {
        EnterClosing();
        SendClose();
    }
}

// clSRProtocol::SendClose: tells the other side that this one closes.
void clSRProtocol::SendClose()
{
    clSRPSegment* Packet = new clSRPSegment( SrpHeaderSize );

    if ( Packet ) {
        Prepare( Packet, SrpFlagBase | SrpVersion | SrpFlagClose, 0 );
        Sent.Add( Packet );
    }
}

// clSRProtocol::EnterClosing
void clSRProtocol::EnterClosing()
{
    ClosingEnd = time( 0 ) + ClosingTime;
    CurrentState = Closing;
    Write = &clSRProtocol::WriteClosed;
    Shutdown = &clSRProtocol::ShutdownClosed;
    Abort = &clSRProtocol::AbortConnected;
    Update = &clSRProtocol::UpdateClosing;
}

// clSRProtocol::Reset: forgets the connection and its data.
void clSRProtocol::Reset()
{
    CurrentState = Closed;
    WaitingData.Clear();
    ReceivedData.Clear();
    Sent.Reset();
    Early.Reset();
    Sent.SetSendSize( LocalWindow );
    Early.SetReceiveSize( LocalWindow );
    PeerId = 0;
    PeerSeed = 0;
    ResendDelay = MaxResendDelay;
    Close();
    Write = &clSRProtocol::WriteClosed;
    Shutdown = &clSRProtocol::ShutdownClosed;
    Abort = &clSRProtocol::AbortClosed;
    Update = &clSRProtocol::UpdateClosed;
}

// clSRProtocol::EnterConnected
void clSRProtocol::EnterConnected()
{
    CurrentState = Connected;
    ClosingEnd = 0;
    KeepAliveEnd = time( 0 ) + KeepAliveTime;
    SilenceEnd = time( 0 ) + SilenceTime;
    Write = &clSRProtocol::WriteConnected;
    Shutdown = &clSRProtocol::ShutdownConnected;
    Abort = &clSRProtocol::AbortConnected;
    Update = &clSRProtocol::UpdateConnected;
}

// clSRProtocol::EnterConnecting
bool clSRProtocol::EnterConnecting()
{
    if ( CurrentState != Closed ) {
        return false;
    }
    CurrentState = Connecting;
    ConnectEnd = time( 0 ) + ConnectTime;
    Write = &clSRProtocol::WriteClosed;
    Shutdown = &clSRProtocol::ShutdownConnected;
    Abort = &clSRProtocol::AbortConnected;
    Update = &clSRProtocol::UpdateConnecting;
    return true;
}

// clSRProtocol::EnterAccepting: takes a number on the server's port and waits for the other side.
bool clSRProtocol::EnterAccepting()
{
    Endpoint = SrpEndpoint::Open( LocalAddress, &LocalPort, &Id, this, false );
    if ( Endpoint == 0 ) {
        return false;
    }
    CurrentState = Accepting;
    ConnectEnd = time( 0 ) + ConnectTime;
    Write = &clSRProtocol::WriteClosed;
    Shutdown = &clSRProtocol::ShutdownClosed;
    Abort = &clSRProtocol::AbortConnected;
    Update = &clSRProtocol::UpdateAccepting;
    return true;
}

// clSRProtocol::EnterListening
void clSRProtocol::EnterListening()
{
    CurrentState = Listening;
    Write = &clSRProtocol::WriteClosed;
    Shutdown = &clSRProtocol::ShutdownClosed;
    Abort = &clSRProtocol::AbortClosed;
    Update = &clSRProtocol::UpdateClosed;
}

// clSRProtocol::IsIdle: whether nothing waits, in either direction.
bool clSRProtocol::IsIdle()
{
    if ( Early.Count == 0 && Sent.Count == 0 && ReceivedData.Used == 0
        && WaitingData.Used == 0 ) {
        return true;
    }
    return false;
}

// clSRPServer::Listen: waits on a port of every address.
bool clSRPServer::Listen( unsigned short InPort )
{
    Endpoint = SrpEndpoint::Listen( LocalAddress, InPort, &Id, this );
    if ( Endpoint == 0 ) {
        return false;
    }
    Endpoint->SetBufferSize( LocalPacketSize );
    EnterListening();
    LocalPort = InPort;
    return true;
}

// clSRPServer::Listen: waits on a port of one address.
bool clSRPServer::Listen( const char* Address, unsigned short InPort )
{
    SetLocalAddress( Address );
    Endpoint = SrpEndpoint::Listen( LocalAddress, InPort, &Id, this );
    if ( Endpoint == 0 ) {
        return false;
    }
    Endpoint->SetBufferSize( LocalPacketSize );
    EnterListening();
    LocalPort = InPort;
    return true;
}

// clSRPServer::Accept: answers who asks and gives out a connection that is ready.
clSRProtocol* clSRPServer::Accept()
{
    if ( CurrentState != Listening ) {
        return 0;
    }
    ReceiveRequests();
    return TakeConnected();
}

// clSRPServer::TakeConnected: runs the connections that are not ready and gives out the first
// that has become so. The caller owns it.
clSRProtocol* clSRPServer::TakeConnected()
{
    ProtocolMap::iterator Position = Pending.begin();

    while ( Position != Pending.end() ) {
        clSRProtocol* Protocol = ( *Position ).second;

        if ( !( Protocol->*Protocol->Update )() ) {
            delete ( *Position ).second;
            Pending.erase( Position++ );
        } else if ( ( *Position ).second->CurrentState == Connected ) {
            ProtocolMap::iterator Found = Position;

            Protocol = ( *Position ).second;
            ++Position;
            Pending.erase( Found );
            return Protocol;
        } else {
            ++Position;
        }
    }
    return 0;
}

// clSRPServer::ReceiveRequests: takes every packet that names no connection.
bool clSRPServer::ReceiveRequests()
{
    Endpoint->Receive();
    while ( !Received.empty() ) {
        clSegment* Packet = Received.front();

        TakeRequest( Packet );
        delete Packet;
        Received.pop_front();
    }
    return true;
}

// clSRProtocol::AnswerSetup: takes the settings of who asked and sends the own ones back.
bool clSRProtocol::AnswerSetup( clSegment* Packet, SrpSetup* Setup )
{
    PeerId = Setup->ConnectionId;
    PeerSeed = Setup->ChecksumSeed;
    PeerWindow = Setup->WindowSize;
    SetPeerAddress( Packet->Address );
    PeerPort = Packet->Port;
    PeerMaxPayload = Setup->MaxPayload;
    PeerPacketSize = PeerMaxPayload + SrpHeaderSize;
    if ( !Endpoint->SetBufferSize( PeerPacketSize ) ) {
        return false;
    }
    Sent.SetSendSize( LocalWindow );
    Early.SetReceiveSize( PeerWindow );

    clSRPSegment* Answer = new clSRPSegment( SrpHeaderSize + sizeof( SrpSetup ) );

    if ( Answer == 0 ) {
        return false;
    }

    SrpSetup* OwnSetup = (SrpSetup*)( Answer->Data + SrpHeaderSize );

    OwnSetup->ConnectionId = Id;
    OwnSetup->ChecksumSeed = LocalSeed;
    OwnSetup->WindowSize = LocalWindow;
    OwnSetup->MaxPayload = LocalMaxPayload;
    Answer->SetPeer( PeerAddress, PeerPort, PeerId, SrpFlagBase | SrpVersion | SrpFlagSetup );
    Answer->Header->SetLength( sizeof( SrpSetup ) );
    Answer->Header->Acknowledge( 0 );
    Answer->Seal( PeerSeed );
    Sent.Add( Answer );
    return true;
}

// clSRPClient::Connect: opens the socket and asks the other side for a connection.
bool clSRPClient::Connect( unsigned int Address, unsigned short InPeerPort,
    unsigned short InLocalPort, bool bShared )
{
    PeerAddress = Address;
    PeerPort = InPeerPort;
    LocalPort = InLocalPort;
    Endpoint = SrpEndpoint::Open( LocalAddress, &LocalPort, &Id, this, bShared );
    if ( Endpoint == 0 ) {
        return false;
    }
    if ( !EnterConnecting() ) {
        return false;
    }
    SetPeerAddress( PeerAddress );

    clSRPSegment* Packet = new clSRPSegment( SrpHeaderSize + sizeof( SrpSetup ) );

    if ( Packet == 0 ) {
        return false;
    }

    SrpSetup* Setup = (SrpSetup*)( Packet->Data + SrpHeaderSize );

    Endpoint->SetBufferSize( LocalPacketSize );
    Setup->ConnectionId = Id;
    Setup->ChecksumSeed = LocalSeed;
    Setup->WindowSize = LocalWindow;
    Setup->MaxPayload = LocalMaxPayload;
    Packet->SetPeer( PeerAddress, PeerPort, 0, SrpFlagBase | SrpVersion | SrpFlagSetup );
    Packet->Header->Length = sizeof( SrpSetup );
    Packet->Header->Sequence = 0;
    Packet->Seal( 0 );
    if ( !Endpoint->Send( Packet ) ) {
        delete Packet;
        return false;
    }
    delete Packet;
    return true;
}

// clSRProtocol::~clSRProtocol: breaks off a connection that is still open.
clSRProtocol::~clSRProtocol()
{
    if ( CurrentState >= Connecting && CurrentState <= Closing ) {
        BreakOff();
    }
    UbiTrace( "Delete SRProtocol\n" );
}

// clSRProtocol::SendDue: sends every packet whose time has come, each with an acknowledgement if
// one waits.
void clSRProtocol::SendDue()
{
    unsigned int Now = time( 0 );
    unsigned short Index = Sent.First;

    while ( SrpWindowSlot* Slot = Sent.NextDue( Index, Now ) ) {
        if ( Acknowledgements.size() != 0 ) {
            Slot->Packet->Header->Acknowledge( Acknowledgements.front() );
            Acknowledgements.pop();
        }
        Slot->Packet->Seal( PeerSeed );

        clSegment* Packet = Slot->Packet;

        if ( !Endpoint->Send( Packet ) ) {
            break;
        }

        unsigned int Due = Now + ResendDelay;

        Slot->SendTime = Now;
        Slot->ResendTime = Due;
    }
}

// clSRProtocol::AbortClosed: the handler Reset installs. The name is invented.
void clSRProtocol::AbortClosed()
{
    Reset();
}
