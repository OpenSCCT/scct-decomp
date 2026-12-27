// connect_element.cpp -- the connection the ubi.com online library sends messages over
//
// The class names come from the type information of the image, the names of the messages from
// the texts the connection prints. The other names are invented.

#include <stdlib.h>
#include "connect_list.h"
#include "empty_text.h"
#include "host_address.h"
#include <string.h>

#include "connect_elem.h"

enum {
    MAX_SEND_SIZE = 1000
};

static int GNextInstance = 1;

// DecodeDatagram: makes a message of a datagram and takes its bytes. A game's message starts
// with the number the other end gave the connection.
clMessage* __stdcall DecodeDatagram( unsigned char* Bytes, int Size, int* ConnectId,
    UbiMessageKeys* Keys )
{
    clMessage* Result = 0;

    if ( !IsMessageSizeValid( Bytes, Size ) ) {
        UbiRelease( Bytes );
        return 0;
    }
    switch ( GetMessageKind( Bytes ) ) {
    case clMessage::Service: {
        clGSMessage* Message = new clGSMessage( Keys );

        Result = Message;
        if ( !Message->Decode( Bytes, Size ) ) {
            delete Message;
            return 0;
        }
        break;
    }
    case clMessage::EncryptedService: {
        clGSEncryptMessage* Message = new clGSEncryptMessage( Keys );

        Result = Message;
        if ( !Message->Decode( Bytes, Size ) ) {
            delete Message;
            return 0;
        }
        break;
    }
    case clMessage::Game: {
        clGameMessage* Message = new clGameMessage( Keys );

        Result = Message;
        if ( !Message->Decode( Bytes, Size ) ) {
            delete Message;
            return 0;
        }

        int BodySize = Message->Size - sizeof( *ConnectId );

        *ConnectId = *(int*)Message->Bytes;

        unsigned char* Body = (unsigned char*)UbiAllocate( BodySize );

        memcpy( Body, Message->Bytes + sizeof( *ConnectId ), BodySize );
        UbiRelease( Message->Bytes );
        Message->Size = BodySize;
        Message->Bytes = Body;
        break;
    }
    default:
        UbiDebugPrint( "Wrong UDPMessage Property\n" );
        break;
    }
    UbiRelease( Bytes );
    return Result;
}

// clConnectElem::clConnectElem: makes the links the flags ask for.
clConnectElem::clConnectElem( int LinkFlags, unsigned InKeepAliveTime, unsigned char InSender,
    unsigned char InReceiver, int InTimeout, int SendBufferSize, int ReceiveBufferSize )
{
    Keys = new UbiMessageKeys( UbiMessageKeys::OwnKey );
    bSecure = false;
    Instance = GNextInstance;
    GNextInstance++;
    Address = 0;
    Port = 0;
    LastKeepAlive = 0;
    KeepAliveTime = InKeepAliveTime;
    Sender = InSender;
    Receiver = InReceiver;
    Timeout = InTimeout;
    RemoteId = 0;
    LocalId = 0;
    SeedRandom();
    if ( LinkFlags & Stream ) {
        Tcp = new clTCPClient;
        Tcp->SetTimeout( Timeout );
    } else {
        Tcp = 0;
    }
    if ( LinkFlags & Datagrams ) {
        Udp = new UbiDatagramSocket( SendBufferSize, ReceiveBufferSize );
    } else {
        Udp = 0;
    }
    SharedUdp = 0;
}

// clConnectElem::clConnectElem: takes links that are open already.
clConnectElem::clConnectElem( clTCPClient* InStream, UbiDatagramSocket* InSharedLink,
    unsigned InKeepAliveTime, unsigned char InSender, unsigned char InReceiver, int InTimeout )
{
    unsigned short RemotePort;

    Keys = new UbiMessageKeys( UbiMessageKeys::OwnKey );
    bSecure = false;
    Instance = GNextInstance;
    GNextInstance++;
    SeedRandom();
    if ( InStream != 0 ) {

        InStream->GetPeerAddress( &Address, &RemotePort );
        InStream->SetTimeout( InTimeout );
    }
    Port = 0;
    LastKeepAlive = 0;
    KeepAliveTime = InKeepAliveTime;
    Sender = InSender;
    Receiver = InReceiver;
    Timeout = InTimeout;
    RemoteId = 0;
    LocalId = 0;
    Tcp = InStream;
    SharedUdp = InSharedLink;
    Udp = 0;
}

// clConnectElem::~clConnectElem
clConnectElem::~clConnectElem()
{
    Disconnect();
    delete Tcp;
    delete Udp;
    delete Keys;
}

// clConnectElem::SendConnectId: tells the other end the number its datagrams must start with.
void clConnectElem::SendConnectId( int Id )
{
    clDataList Data;

    UbiDebugPrint( "Send UDPConnectID: %d\n", Id );
    Data.Add( Id );
    Send( MESSAGE_CONNECT_ID, 2, 8, &Data );
}

// clConnectElem::ReadConnectId: takes the number the other end wants to see.
void clConnectElem::ReadConnectId( const clDataList* Data )
{
    Data->GetNumber( &RemoteId, 0 );
    UbiDebugPrint( "Read UDPConnectID: %d\n", RemoteId );
    SendConnectEvent();
}

// clConnectElem::SendConnectEvent: sends a first datagram, which shows the other end the port.
void clConnectElem::SendConnectEvent()
{
    UbiDebugPrint( "Send EVENT_UDPCONNECT\n" );

    unsigned char Empty = 0;

    SendToGame( EVENT_UDPCONNECT, 0, UBI_PRIORITY_REPLACE, &Empty, sizeof( Empty ) );
}

// clConnectElem::Connect: opens the links; datagrams go to the port after the stream's.
bool clConnectElem::Connect( const char* Name, unsigned short InPort, unsigned short LocalPort )
{
    ResolveAddress( Name, &Address );
    if ( Tcp != 0 ) {
        if ( !Tcp->Connect( Address, InPort ) ) {
            return false;
        }
    }
    if ( Udp != 0 ) {
        if ( !Udp->Open( 0, LocalPort, false, true ) ) {
            return false;
        }
        LocalId = rand();
        while ( LocalId == 0 ) {
            LocalId = rand();
        }
        SendConnectId( LocalId );
        Update();
        Port = InPort + 1;
    }
    return true;
}

// clConnectElem::Disconnect
bool clConnectElem::Disconnect()
{
    Update();
    if ( Tcp != 0 ) {
        if ( !Tcp->Close() ) {
            return false;
        }
    }
    if ( Udp != 0 ) {
        if ( !Udp->Close() ) {
            return false;
        }
        RemoteId = 0;
        LocalId = 0;
    }
    return true;
}

// clConnectElem::Update: moves what arrived and what waits, and keeps the stream alive.
bool clConnectElem::Update()
{
    if ( Tcp != 0 ) {
        if ( !Tcp->bConnected ) {
            return false;
        }
        if ( !Tcp->SendQueued() ) {
            return false;
        }
        if ( !Tcp->Receive() ) {
            return false;
        }
    }
    if ( !ReceiveMessages() ) {
        return false;
    }
    SendMessages();
    if ( Tcp != 0 ) {
        long Now = time( 0 );
        unsigned IdleTime = Tcp->GetIdleTime();

        if ( IdleTime > KeepAliveTime
            && (unsigned)( Now - LastKeepAlive ) > KeepAliveTime && KeepAliveTime != 0 ) {
            clDataList Data;
            clGSMessage* Message =
                new clGSMessage( Keys, MESSAGE_STILL_ALIVE, 0, Sender, Receiver, &Data );

            Queue( Message );
            LastKeepAlive = Now;
            delete Message;
        }
        if ( Tcp->Error != 0 ) {
            return false;
        }
    }

    clPointerList<clGameMessage*>::iterator Position = Unsent.begin();

    while ( Position != Unsent.end() ) {
        UbiDatagramSocket* Link;

        if ( Udp != 0 ) {
            Link = Udp;
        } else {
            Link = SharedUdp;
        }
        if ( Link != 0 ) {
            clGameMessage* Message = *Position;
            unsigned Size = Message->Size;
            unsigned char* Bytes = (unsigned char*)UbiAllocate( Size + sizeof( RemoteId ) );

            *(int*)Bytes = RemoteId;
            memcpy( Bytes + sizeof( RemoteId ), Message->Bytes, Size );
            Size += sizeof( RemoteId );

            clGameMessage* Datagram = new clGameMessage( Keys, Message->Player, Message->Type,
                Message->Priority, Bytes, Size );

            UbiRelease( Bytes );

            unsigned char* Encoded = Datagram->Encode( &Size );
            bool bSent = Link->SendTo( Encoded, Size, Address, Port );

            delete Datagram;
            UbiRelease( Encoded );
            if ( !bSent ) {
                break;
            }
        }
        Unsent.Erase( Position++ );
    }
    return true;
}

// clConnectElem::SendMessages: hands the stream what waits, a piece at a time.
bool clConnectElem::SendMessages()
{
    if ( Tcp != 0 && !Tcp->bConnected ) {
        return false;
    }

    bool bSent = true;

    while ( Outgoing.Total != 0 && bSent ) {
        int Size;
        unsigned char* Bytes = Outgoing.Gather( MAX_SEND_SIZE, &Size );

        if ( Tcp != 0 ) {
            bSent = Tcp->Send( (const char*)Bytes, Size );
        }
        if ( bSent ) {
            Outgoing.RemoveSent( Size );
        }
        UbiRelease( Bytes );
    }
    return true;
}

// clConnectElem::Send: queues a message between two services.
bool clConnectElem::Send( unsigned char Type, unsigned char InSender, unsigned char InReceiver,
    const clDataList* Data )
{
    clGSMessage* Message = new clGSMessage( Keys, Type, 0, InSender, InReceiver, Data );

    Outgoing.Insert( 0, Message );
    delete Message;
    return true;
}

// clConnectElem::Queue: queues a message, enciphered with the keys of this connection.
bool clConnectElem::Queue( clMessage* Message )
{
    UbiMessageKeys* MessageKeys = Message->Keys;

    Message->Keys = Keys;
    Outgoing.Insert( 0, Message );
    Message->Keys = MessageKeys;
    return true;
}

// clConnectElem::SendInOrder: queues a message behind all others.
bool clConnectElem::SendInOrder( unsigned char Type, const clDataList* Data )
{
    clGSMessage* Message = new clGSMessage( Keys, Type, 0, Sender, Receiver, Data );

    Outgoing.Append( Message );
    delete Message;
    return true;
}

// clConnectElem::SendSecure: queues a message enciphered with the session key.
bool clConnectElem::SendSecure( unsigned char Type, unsigned char InSender,
    unsigned char InReceiver, const clDataList* Data )
{
    if ( !bSecure ) {
        return false;
    }
    UbiDebugPrint( "Sending Encrypted Message\n" );

    clGSEncryptMessage* Message =
        new clGSEncryptMessage( Keys, Type, 0, InSender, InReceiver, Data );

    Outgoing.Insert( 0, Message );
    delete Message;
    return true;
}

// clConnectElem::SendToGame: queues a message to another player's game.
bool clConnectElem::SendToGame( unsigned char Type, unsigned short Player,
    unsigned char Priority, const unsigned char* Bytes, unsigned Size )
{
    clGameMessage* Message = new clGameMessage( Keys, Player, Type, Priority, Bytes, Size );
    bool bResult = QueueGameMessage( Message );

    delete Message;
    return bResult;
}

// clConnectElem::IsDatagramLinkReady: whether the two ends know each other's numbers; asks
// again when they do not.
bool clConnectElem::IsDatagramLinkReady()
{
    if ( Udp == 0 && SharedUdp == 0 ) {
        return true;
    }
    if ( RemoteId != 0 ) {
        if ( Port == 0 ) {
            SendConnectId( LocalId );
        } else {
            return true;
        }
    }
    return false;
}

// clConnectElem::TakeServiceMessage: the next message of the stream. The connection's own
// messages stop here.
clMessage* clConnectElem::TakeServiceMessage()
{
    clMessage* Message = Incoming.Take();

    if ( Message != 0 && Message->MessageKind == clMessage::Service ) {
        switch ( Message->Type ) {
        case MESSAGE_KEYS:
            HandleKeyMessage( ( (clGSMessage*)Message )->Data );
            delete Message;
            return 0;
        case MESSAGE_CONNECT_ID:
            ReadConnectId( ( (clGSMessage*)Message )->Data );
            delete Message;
            return 0;
        }
    }
    return Message;
}

// clConnectElem::ReceiveDatagram: the message of the next datagram that carries this
// connection's number.
clMessage* clConnectElem::ReceiveDatagram()
{
    if ( Udp != 0 ) {
        unsigned RemoteAddress;
        unsigned short RemotePort;
        int Size;
        unsigned char* Bytes = Udp->Receive( &RemoteAddress, &RemotePort, &Size );

        if ( Bytes != 0 ) {
            int ConnectId;
            clMessage* Message = DecodeDatagram( Bytes, Size, &ConnectId, Keys );

            if ( Message == 0 ) {
                UbiDebugPrint( "UDPMessage Not decoded\n" );
                return 0;
            }
            if ( ConnectId == LocalId ) {
                Port = RemotePort;
                if ( Message->MessageKind == clMessage::Game
                    && Message->Type == EVENT_UDPCONNECT ) {
                    UbiDebugPrint( "Read EVENT_UDPCONNECT\n" );
                    delete Message;
                    return 0;
                }
                return Message;
            }
            UbiDebugPrint( "Incorrect UDPConnectID %d\n", ConnectId );
            delete Message;
        }
    }
    return 0;
}

// clConnectElem::TakeMessage: the next message of the stream, or else a datagram.
clMessage* clConnectElem::TakeMessage( unsigned char* Source )
{
    clMessage* Message;

    *Source = Stream;
    Message = TakeServiceMessage();
    if ( Message == 0 ) {
        *Source = Datagrams;
        Message = ReceiveDatagram();
    }
    return Message;
}

// clConnectElem::InitializeSecureTransmission: exchanges keys with the other end and waits
// until both have them.
bool clConnectElem::InitializeSecureTransmission()
{
    UbiDebugPrint( "InitializeSecureTransmission\n" );
    if ( bSecure ) {
        UbiDebugPrint( "Encryption Already Enabled: returning true\n" );
        return true;
    }
    if ( !Tcp->bConnected ) {
        UbiDebugPrint( "Connection Not Ready: returning false\n" );
        return false;
    }

    UbiRsaPublicKey PublicKey;

    Keys->GetPublicKey( &PublicKey );
    SendKeys( KEYS_PUBLIC_KEY, (const char*)&PublicKey, sizeof( PublicKey ) );

    unsigned Start = time( 0 );

    while ( time( 0 ) - Start < SECURE_TIMEOUT ) {
        UbiDebugPrint( "Waiting\n" );
        if ( !Update() ) {
            UbiDebugPrint( "Disconnected: returning false\n" );
            return false;
        }
        delete TakeServiceMessage();
        if ( bSecure ) {
            UbiDebugPrint( "Encryption Established: returning true\n" );
            return true;
        }
    }
    UbiDebugPrint( "Encryption Timeout: returning false\n" );
    bSecure = false;
    return false;
}

// clConnectElem::HandleKeyMessage: a step of the exchange of keys.
void clConnectElem::HandleKeyMessage( const clDataList* Data )
{
    clDataList Body;
    unsigned short Step;

    if ( !Data->GetNumber( &Step, 0 ) ) {
        return;
    }
    if ( !Data->GetList( &Body, 1 ) ) {
        return;
    }
    switch ( Step ) {
    case KEYS_PUBLIC_KEY:
        HandlePublicKey( &Body );
        break;
    case KEYS_SESSION_KEY:
        HandleSessionKey( &Body );
        break;
    case KEYS_CLEAR:
        ClearSecure();
        break;
    }
}

// clConnectElem::HandlePublicKey: answers the other end's public key with the session key.
void clConnectElem::HandlePublicKey( const clDataList* Data )
{
    int Step = 0;
    unsigned int KeySize;
    UbiRsaPublicKey PublicKey;

    UbiDebugPrint( "Read Public Key Msg\n" );
    if ( Data->GetNumber( &Step, 0 ) && Data->GetNumber( &KeySize, 1 )
        && Data->GetBytes( &PublicKey, KeySize, 2 ) ) {
        unsigned OutputSize;
        UbiSessionKey SessionKey = Keys->SessionKey;

        Keys->EncryptWithPublicKey(
            &PublicKey, SessionKey.Bytes, SessionKey.Size, 0, &OutputSize );

        unsigned char* Output = (unsigned char*)UbiAllocate( OutputSize );

        Keys->EncryptWithPublicKey(
            &PublicKey, SessionKey.Bytes, SessionKey.Size, Output, &OutputSize );
        SendSessionKey( 1, (const char*)Output, OutputSize );
        bSecure = true;
        UbiRelease( Output );
    }
}

// clConnectElem::HandleSessionKey: takes the session key the other end made.
void clConnectElem::HandleSessionKey( const clDataList* Data )
{
    clDataList Unused;   // NOTE: original constructs this and never uses it
    int Step = 0;
    unsigned InputSize;

    if ( !Data->GetNumber( &Step, 0 ) ) {
        return;
    }
    if ( !Data->GetNumber( &InputSize, 1 ) ) {
        return;
    }

    unsigned char* Input = (unsigned char*)UbiAllocate( InputSize );

    if ( !Data->GetBytes( Input, InputSize, 2 ) ) {
        UbiRelease( Input );
        return;
    }

    UbiSessionKey SessionKey;

    Keys->DecryptWithPrivateKey( Input, InputSize, 0, &SessionKey.Size );

    unsigned char* Output = (unsigned char*)UbiAllocate( SessionKey.Size );

    SessionKey.Bytes = Output;
    Keys->DecryptWithPrivateKey( Input, InputSize, SessionKey.Bytes, &SessionKey.Size );
    Keys->SetSessionKey( &SessionKey );
    UbiRelease( SessionKey.Bytes );
    UbiRelease( Input );
    bSecure = true;
}

// clConnectElem::ClearSecure
void clConnectElem::ClearSecure()
{
    bSecure = false;
}

// clConnectElem::SendSessionKey
void clConnectElem::SendSessionKey( unsigned int Step, const char* Bytes, unsigned int Size )
{
    clDataList Message;
    clDataList Body;
    int Kind = KEYS_SESSION_KEY;

    Message.Add( Kind );
    Body.Add( Step );
    Body.Add( Size );
    Body.Add( Bytes, Size );
    Message.Add( Body );
    Send( MESSAGE_KEYS, 8, 2, &Message );
}

// clConnectElem::ReceiveMessages: decodes every whole message the stream brought.
// Returns false for bytes that are not a message, an unknown kind or a failed decode.
bool clConnectElem::ReceiveMessages()
{
    unsigned Available = 0;

    for ( ;; ) {
        if ( Tcp != 0 ) {
            Available = Tcp->Received.Used;
        }
        if ( Available < UBI_SERVICE_HEADER_SIZE ) {
            break;
        }
        if ( Available > UBI_GAME_HEADER_SIZE ) {
            Available = UBI_GAME_HEADER_SIZE;
        }

        unsigned char Header[8];

        if ( Tcp != 0 && !Tcp->Received.Peek( Available, (char*)Header ) ) {
            break;
        }

        int Size = UbiMessageHeader::GetSize( (UbiMessageHeader*)Header );

        if ( !IsMessageSizeValid( Header, Available ) ) {
            UbiDebugPrint( "The Message format is not correct\n" );
            return false;
        }
        if ( Tcp != 0 && Tcp->Received.Used < Size ) {
            break;
        }

        unsigned char* Bytes = (unsigned char*)UbiAllocate( Size );

        if ( Tcp != 0 && !Tcp->Received.Read( Size, (char*)Bytes ) ) {
            UbiDebugPrint( "Error: could not read the fifo.\n" );
            UbiRelease( Bytes );
            return false;
        }

        unsigned char Kind = GetMessageKind( Bytes );
        clMessage* Message = 0;

        switch ( Kind ) {
        case clMessage::Service:
            Message = new clGSMessage( Keys );
            if ( !Message->Decode( Bytes, Size ) ) {
                UbiDebugPrint( "Error decoding message\n" );
                UbiRelease( Bytes );
                delete Message;
                return false;
            }
            break;
        case clMessage::Game:
            Message = new clGameMessage( Keys );
            if ( !Message->Decode( Bytes, Size ) ) {
                UbiDebugPrint( "Error decoding message\n" );
                UbiRelease( Bytes );
                delete Message;
                return false;
            }
            break;
        case clMessage::EncryptedService:
            Message = new clGSEncryptMessage( Keys );
            if ( !Message->Decode( Bytes, Size ) ) {
                UbiDebugPrint( "Error decoding message\n" );
                UbiRelease( Bytes );
                delete Message;
                return false;
            }
            UbiDebugPrint( "Read Encrypted Message\n" );
            break;
        }
        if ( Message == 0 ) {
            UbiRelease( Bytes );
            return false;
        }
        Incoming.Insert( 0, Message );
        UbiRelease( Bytes );
    }
    return true;
}

// clConnectElem::QueueGameMessage: a message that may be lost goes as a datagram and takes the
// place of an older one of its kind; the others go over the stream. The message is enciphered
// with the keys of this connection and gets its own back.
bool clConnectElem::QueueGameMessage( clGameMessage* Message )
{
    UbiMessageKeys* MessageKeys = Message->Keys;
    bool bResult = false;
    UbiMessageKeys* ConnectionKeys = Keys;

    Message->Keys = ConnectionKeys;
    if ( Message->Priority & UBI_PRIORITY_REPLACE ) {
        if ( IsDatagramLinkReady() ) {
            clPointerList<clGameMessage*>::iterator Position = Unsent.begin();

            for ( ; Position != Unsent.end(); ++Position ) {
                clGameMessage* Older = *Position;
                bool bSame = Older->Type == Message->Type;

                bSame &= Older->Player == Message->Player;
                bSame &= Older->Bytes[0] == Message->Bytes[0];
                // guess: messages of types 2 and 3 carry two more bytes that tell them apart
                if ( bSame && ( Message->Type == 3 || Message->Type == 2 ) ) {
                    bSame &= Older->Bytes[1] == Message->Bytes[1]
                        && Older->Bytes[2] == Message->Bytes[2];
                }
                if ( bSame ) {
                    Unsent.Erase( Position );
                    break;
                }
            }

            clGameMessage* Copy = new clGameMessage( *Message );

            Unsent.push_back( Copy );
            bResult = true;
        }
    } else {
        Outgoing.Insert( Message->Player, Message );
        bResult = true;
    }
    Message->Keys = MessageKeys;
    return bResult;
}

// clConnectElem::GetMessage
clMessage* clConnectElem::GetMessage()
{
    unsigned char Source;

    return TakeMessage( &Source );
}

// clConnectElem::SendClearKeys: tells the other end to stop enciphering.
void clConnectElem::SendClearKeys()
{
    clDataList Data;

    Data.Add( KEYS_CLEAR );
    Send( MESSAGE_KEYS, 8, 2, &Data );
}

// clConnectElem::GetLocalAddress: the address of this computer on the stream.
bool clConnectElem::GetLocalAddress( char* Address )
{
    unsigned short Port;

    if ( Tcp != 0 ) {
        return Tcp->GetLocalAddress( Address, &Port );
    }
    return false;
}

// clConnectList::clConnectList
clConnectList::clConnectList( int LinkFlags, unsigned InKeepAliveTime, unsigned char InSender,
    unsigned char InReceiver, int InTimeout, int SendBufferSize, int ReceiveBufferSize )
{
    KeepAliveTime = InKeepAliveTime;
    Sender = InSender;
    Receiver = InReceiver;
    Timeout = InTimeout;
    Keys = new UbiMessageKeys( UbiMessageKeys::OwnKey );
    clConnectElem::SeedRandom();
    if ( LinkFlags & clConnectElem::Stream ) {
        Server = new clTCPServer;
    } else {
        Server = 0;
    }
    if ( LinkFlags & clConnectElem::Datagrams ) {
        Udp = new UbiDatagramSocket( SendBufferSize, ReceiveBufferSize );
    } else {
        Udp = 0;
    }
}

// clConnectList::~clConnectList
clConnectList::~clConnectList()
{
    delete Server;
    delete Udp;
    delete Keys;
}

// clConnectList::Open: waits for connections at a port and for datagrams at the one behind it.
// Returns the port, or -1.
int clConnectList::Open( unsigned short Port, int Mode )
{
    if ( Server == 0 ) {
        return -1;
    }

    unsigned short StreamPort = Port;
    unsigned short DatagramPort = Port + 1;

    for ( ;; ) {
        switch ( Mode ) {
        case NextFreePort:
            while ( !Server->Open( StreamPort ) ) {
                if ( StreamPort >= LastPort ) {
                    StreamPort = FirstUserPort;
                } else {
                    StreamPort++;
                }
            }
            DatagramPort = StreamPort + 1;
            break;
        case ThisPortOnly:
            if ( !Server->Open( Port ) ) {
                return -1;
            }
            break;
        }
        if ( Udp == 0 || Udp->Open( 0, DatagramPort, false, true ) ) {
            break;
        }
        switch ( Mode ) {
        case NextFreePort:
            Server->Close();
            StreamPort = DatagramPort + 1;
            continue;
        case ThisPortOnly:
            return -1;
        }
        break;
    }
    return StreamPort;
}

// clConnectList::NewLocalId: a random number no connection has yet.
int clConnectList::NewLocalId()
{
    int Id;

    do {
        Id = rand();
        while ( Id == 0 ) {
            Id = rand();
        }

        ExtAlloc::map<int, int, _STL::less<int> >::iterator Found = LocalIds.find( Id );

        if ( Found == LocalIds.end() ) {
            return Id;
        }
    } while ( true );
}

// clConnectList::SendConnectId: tells the other end the number its datagrams have to carry.
void clConnectList::SendConnectId( int Id, int LocalId )
{
    clDataList Data;

    Data.Add( LocalId );
    Send( Id, MESSAGE_CONNECT_ID, 2, 8, &Data );
}

// clConnectList::Update: sends and receives for every connection. Removes the first one that is
// broken and returns its number.
int clConnectList::Update()
{
    for ( iterator Position = begin(); Position != end(); Position++ ) {
        if ( !( *Position ).second->Update() ) {
            int Id = ( *Position ).first;

            LocalIds.erase( Id );
            Erase( Position );
            return Id;
        }
    }
    return 0;
}

// clConnectList::Update: the same for the connections behind a number.
bool clConnectList::Update( int* Id )
{
    iterator Position = upper_bound( *Id );

    while ( Position != end() ) {
        if ( ( *Position ).second->Update() ) {
            Position++;
        } else {
            *Id = ( *Position ).first;
            LocalIds.erase( *Id );
            Erase( Position );
            return true;
        }
    }
    return false;
}

// clConnectList::Remove: closes a connection.
bool clConnectList::Remove( int Id )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        Erase( Found );
        LocalIds.erase( Id );
        return true;
    }
    return false;
}

// clConnectList::GetAddress: the address of the other end as a text.
bool clConnectList::GetAddress( int Id, char* Text )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        if ( Server != 0 ) {
            WriteAddress( *(in_addr*)&( *Found ).second->Address, Text );
        } else {
            strcpy( Text, GUbiEmptyText );
        }
        return true;
    }
    return false;
}

// clConnectList::TakeServiceMessage: the next message of a service, and whose it is.
clMessage* clConnectList::TakeServiceMessage( int* Id )
{
    for ( iterator Position = begin(); Position != end(); ++Position ) {
        clMessage* Message = ( *Position ).second->TakeServiceMessage();

        if ( Message != 0 ) {
            *Id = ( *Position ).second->Instance;
            return Message;
        }
    }
    return 0;
}

// clConnectList::ReceiveDatagram: the next message that came as a datagram, and whose it is.
clMessage* clConnectList::ReceiveDatagram( int* Id )
{
    unsigned short Port = 0;

    if ( Udp != 0 ) {
        unsigned int Address;
        int Size;
        unsigned char* Bytes = Udp->Receive( &Address, &Port, &Size );

        if ( Bytes != 0 ) {
            int LocalId;
            clMessage* Message = DecodeDatagram( Bytes, Size, &LocalId, 0 );

            if ( Message != 0 ) {
                clConnectElem* Element = FindByLocalId( LocalId );

                if ( Element != 0 ) {
                    Element->Port = Port;
                    if ( Message->MessageKind == clMessage::Game && Message->Type == EVENT_UDPCONNECT ) {
                        delete Message;
                        return 0;
                    }
                    *Id = Element->Instance;
                    return Message;
                }
                delete Message;
            }
        }
    }
    for ( iterator Position = begin(); Position != end(); ++Position ) {
        clMessage* Message = ( *Position ).second->ReceiveDatagram();

        if ( Message != 0 ) {
            *Id = ( *Position ).second->Instance;
            return Message;
        }
    }
    return 0;
}

// clConnectList::SendConnectEvent: sends a first datagram, which shows the other end the port.
void clConnectList::SendConnectEvent( int Id )
{
    unsigned char Empty = 0;

    SendToGame( Id, EVENT_UDPCONNECT, 0, UBI_PRIORITY_REPLACE, &Empty, sizeof( Empty ) );
}

// clConnectList::GetMessage: the next message, whose it is and which link brought it.
clMessage* clConnectList::GetMessage( int* Id, unsigned char* Link )
{
    clMessage* Message = TakeServiceMessage( Id );

    *Link = clConnectElem::Stream;
    if ( Message == 0 ) {
        *Link = clConnectElem::Datagrams;
        Message = ReceiveDatagram( Id );
    }
    return Message;
}

// clConnectList::Send: sends a message to one connection.
bool clConnectList::Send( int Id, unsigned char Type, unsigned char InSender,
    unsigned char InReceiver, const clDataList* Data )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        ( *Found ).second->Send( Type, InSender, InReceiver, Data );
        return true;
    }
    return false;
}

// clConnectList::SendSecure: the same, enciphered.
bool clConnectList::SendSecure( int Id, unsigned char Type, unsigned char InSender,
    unsigned char InReceiver, const clDataList* Data )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        return ( *Found ).second->SendSecure( Type, InSender, InReceiver, Data );
    }
    return false;
}

// clConnectList::Queue: queues a message for one connection.
bool clConnectList::Queue( int Id, clMessage* Message )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        ( *Found ).second->Queue( Message );
        return true;
    }
    return false;
}

// clConnectList::SendToAll: sends a message to every connection.
bool clConnectList::SendToAll( unsigned char Type, unsigned char InSender,
    unsigned char InReceiver, const clDataList* Data )
{
    for ( iterator Position = begin(); Position != end(); ++Position ) {
        ( *Position ).second->Send( Type, InSender, InReceiver, Data );
    }
    return true;
}

// clConnectList::QueueForAll: queues a message for every connection.
bool clConnectList::QueueForAll( clMessage* Message )
{
    for ( iterator Position = begin(); Position != end(); ++Position ) {
        ( *Position ).second->Queue( Message );
    }
    return true;
}

// clConnectList::SendToGame: sends bytes of the game to one connection.
bool clConnectList::SendToGame( int Id, unsigned char Type, unsigned short Player,
    unsigned char Priority, const unsigned char* Bytes, unsigned Size )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        return ( *Found ).second->SendToGame( Type, Player, Priority, Bytes, Size );
    }
    return false;
}

// clConnectList::QueueGameMessage: queues a message of the game for one connection.
bool clConnectList::QueueGameMessage( int Id, clGameMessage* Message )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        ( *Found ).second->QueueGameMessage( Message );
        return true;
    }
    return false;
}

// clConnectList::FindByLocalId: the connection a number of a datagram belongs to.
clConnectElem* clConnectList::FindByLocalId( int LocalId )
{
    ExtAlloc::map<int, int, _STL::less<int> >::iterator Entry = LocalIds.find( LocalId );

    if ( Entry != LocalIds.end() ) {
        iterator Found = find( ( *Entry ).second );

        if ( Found != end() ) {
            return ( *Found ).second;
        }
    }
    return 0;
}

// clConnectList::IsDatagramLinkReady
bool clConnectList::IsDatagramLinkReady( int Id )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        return ( *Found ).second->IsDatagramLinkReady();
    }
    return false;
}

// clConnectList::IsSecure
bool clConnectList::IsSecure( int Id )
{
    iterator Found = find( Id );

    if ( Found != end() ) {
        return ( *Found ).second->IsSecure();
    }
    return false;
}
