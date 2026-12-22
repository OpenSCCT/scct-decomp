// versus_sr_protocol_end.cpp -- the end of a connection of the ubi.com reliable protocol, and
// the sending of what is due

#include "versus_sr_protocol.h"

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
