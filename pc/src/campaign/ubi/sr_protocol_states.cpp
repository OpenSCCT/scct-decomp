// sr_protocol_states.cpp -- the states of the ubi.com reliable protocol: what each sends, takes in
// and gives up on

#include "sr_protocol.h"

// SRProtocol::SRProtocol: sets the times, in seconds, and the sizes the protocol begins with.
SRProtocol::SRProtocol()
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
    LocalSeed = (unsigned short)( time( 0 ) + (unsigned int)&LocalSeed );
    Reset();
    WaitingData.Limit = 500;
}

// SRProtocol::Read: gives out received bytes, if that many are there.
bool SRProtocol::Read( void* Data, int Count, bool bPeek )
{
    if ( Count > ReceivedData.Used ) {
        return false;
    }
    if ( bPeek ) {
        return ReceivedData.Peek( Count, (char*)Data );
    }
    return ReceivedData.Read( Count, (char*)Data );
}

// SRProtocol::WriteConnected: keeps data to be sent, all of it or nothing.
int SRProtocol::WriteConnected( const void* Data, int Count )
{
    return WaitingData.Write( (const char*)Data, Count ) ? Count : 0;
}

// SRProtocol::UpdateConnected
bool SRProtocol::UpdateConnected()
{
    ReceiveConnected();
    SendWaiting();
    return true;
}

// SRProtocol::UpdateConnecting: gives up when no answer came in time.
bool SRProtocol::UpdateConnecting()
{
    if ( (unsigned int)time( 0 ) > ConnectEnd ) {
        ( this->*Abort )();
        return false;
    }
    ReceiveConnecting();
    return true;
}

// SRProtocol::UpdateClosing: sends and receives until the time to close is over.
bool SRProtocol::UpdateClosing()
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

// SRProtocol::SendWaiting: packs waiting data while the window has room, then sends.
bool SRProtocol::SendWaiting()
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

        SrpOwnPacket* Packet = new SrpOwnPacket( PeerPacketSize );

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

// SRProtocol::SendAcknowledgements: sends what no other packet carried.
void SRProtocol::SendAcknowledgements()
{
    while ( Acknowledgements.size() != 0 ) {
        SrpOwnPacket* Packet = new SrpOwnPacket( SrpHeaderSize );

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

// SRProtocol::ReceiveConnected: takes every packet that came, then the data now in order.
bool SRProtocol::ReceiveConnected()
{
    Endpoint->Receive();
    KeepAlive();
    while ( !Received.empty() ) {
        SrpPacket* Packet = NextReceived();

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

// SRProtocol::ReceiveConnecting: the same while the answer to the first packet is awaited.
bool SRProtocol::ReceiveConnecting()
{
    Endpoint->Receive();
    while ( !Received.empty() ) {
        SrpPacket* Packet = NextReceived();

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

// SRProtocol::ReceiveClosing: the same while the last packets are under way.
bool SRProtocol::ReceiveClosing()
{
    Endpoint->Receive();
    while ( !Received.empty() ) {
        SrpPacket* Packet = NextReceived();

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

// SRProtocol::AcceptSetup: takes the other side's settings from its answer.
bool SRProtocol::AcceptSetup( SrpPacket* Packet )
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

// SRProtocol::KeepAlive: gives up a silent connection, or sends an empty packet to keep it.
void SRProtocol::KeepAlive()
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
            SrpOwnPacket* Packet = new SrpOwnPacket( SrpHeaderSize );

            if ( Packet ) {
                Prepare( Packet, SrpFlagBase | SrpVersion, 0 );
                Sent.Add( Packet );
            }
        }
    }
}

// SRProtocol::ShutdownConnected: begins to close, still sending what waits.
void SRProtocol::ShutdownConnected()
{
    EnterClosing();
    bCloseSent = true;
    SendClose();
}

// SRProtocol::AbortConnected: tells the other side three times and does not wait.
void SRProtocol::AbortConnected()
{
    SrpOwnPacket* Packet = new SrpOwnPacket( SrpHeaderSize );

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

// SRProtocol::ReceiveClose: the other side closes; one that answers ends the wait.
void SRProtocol::ReceiveClose( SrpPacket* Packet )
{
    if ( Packet->Header->Flags & SrpFlagAbort ) {
        EnterClosing();
        ClosingEnd = 0;
    } else {
        EnterClosing();
        SendClose();
    }
}

// SRProtocol::SendClose: tells the other side that this one closes.
void SRProtocol::SendClose()
{
    SrpOwnPacket* Packet = new SrpOwnPacket( SrpHeaderSize );

    if ( Packet ) {
        Prepare( Packet, SrpFlagBase | SrpVersion | SrpFlagClose, 0 );
        Sent.Add( Packet );
    }
}

// SRProtocol::EnterClosing
void SRProtocol::EnterClosing()
{
    ClosingEnd = time( 0 ) + ClosingTime;
    CurrentState = Closing;
    Write = &SRProtocol::WriteClosed;
    Shutdown = &SRProtocol::ShutdownClosed;
    Abort = &SRProtocol::AbortConnected;
    Update = &SRProtocol::UpdateClosing;
}

// SRProtocol::Reset: forgets the connection and its data.
void SRProtocol::Reset()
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
    Write = &SRProtocol::WriteClosed;
    Shutdown = &SRProtocol::ShutdownClosed;
    Abort = &SRProtocol::AbortClosed;
    Update = &SRProtocol::UpdateClosed;
}

// SRProtocol::EnterConnected
void SRProtocol::EnterConnected()
{
    CurrentState = Connected;
    ClosingEnd = 0;
    KeepAliveEnd = time( 0 ) + KeepAliveTime;
    SilenceEnd = time( 0 ) + SilenceTime;
    Write = &SRProtocol::WriteConnected;
    Shutdown = &SRProtocol::ShutdownConnected;
    Abort = &SRProtocol::AbortConnected;
    Update = &SRProtocol::UpdateConnected;
}

// SRProtocol::EnterConnecting
bool SRProtocol::EnterConnecting()
{
    if ( CurrentState != Closed ) {
        return false;
    }
    CurrentState = Connecting;
    ConnectEnd = time( 0 ) + ConnectTime;
    Write = &SRProtocol::WriteClosed;
    Shutdown = &SRProtocol::ShutdownConnected;
    Abort = &SRProtocol::AbortConnected;
    Update = &SRProtocol::UpdateConnecting;
    return true;
}

// SRProtocol::Connect: opens the socket and asks the other side for a connection.
bool SRProtocol::Connect( unsigned int Address, unsigned short InPeerPort,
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

    SrpOwnPacket* Packet = new SrpOwnPacket( SrpHeaderSize + sizeof( SrpSetup ) );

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

// SRProtocol::~SRProtocol: breaks off a connection that is still open.
SRProtocol::~SRProtocol()
{
    if ( CurrentState >= Connecting && CurrentState <= Closing ) {
        BreakOff();
    }
    UbiTrace( "Delete SRProtocol\n" );
}

// SRProtocol::SendDue: sends every packet whose time has come, each with an acknowledgement if
// one waits.
void SRProtocol::SendDue()
{
    unsigned int Now = time( 0 );
    unsigned short Index = Sent.First;

    while ( SrpWindowSlot* Slot = Sent.NextDue( Index, Now ) ) {
        if ( Acknowledgements.size() != 0 ) {
            Slot->Packet->Header->Acknowledge( Acknowledgements.front() );
            Acknowledgements.pop();
        }
        Slot->Packet->Seal( PeerSeed );

        SrpPacket* Packet = Slot->Packet;

        if ( !Endpoint->Send( Packet ) ) {
            break;
        }

        unsigned int Due = Now + ResendDelay;

        Slot->SendTime = Now;
        Slot->ResendTime = Due;
    }
}

// SRProtocol::AbortClosed: the handler Reset installs. The name is invented.
void SRProtocol::AbortClosed()
{
    Reset();
}
