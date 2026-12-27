// tcp_server.cpp -- the ubi.com library's server for connections and the clients it takes
#include "tcp_protocol.h"

// clTCPServer::Open
bool clTCPServer::Open( unsigned short Port )
{
    bool bOpen = Socket.CreateStream() && Socket.SetNonBlocking( true )
        && Socket.SetNoDelay( true ) && Socket.SetReuseAddress( true )
        && Socket.Bind( INADDR_ANY, Port ) && Socket.Listen();

    if ( !bOpen ) {
        Error = Socket.GetError();
        Close();
        return false;
    }
    bConnected = true;
    return true;
}

// clTCPServer::Accept: makes the connection of a client that waits; null when there is none.
clTCPClient* clTCPServer::Accept()
{
    UbiSocket* Accepted;
    clTCPClient* Client = 0;
    bool bReady = Socket.Accept( &Accepted );

    if ( bReady ) {
        Client = new clTCPClient( Accepted );
        bReady = Accepted->SetNonBlocking( true ) && Accepted->SetNoDelay( true );
    }
    if ( !bReady ) {
        Error = Socket.GetError();
        delete Client;
        return 0;
    }
    Client->SetTimeout( Timeout );
    Client->bConnected = true;
    delete Accepted;
    return Client;
}
