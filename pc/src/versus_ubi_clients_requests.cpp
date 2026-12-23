// versus_ubi_clients_requests.cpp -- requests UbiClients hands on to one of its clients
//
// Each function passes its arguments unchanged. A request is named after the number of its message.

#include "versus_ubi_clients.h"

// UbiClients::SendAccountRequest5d
bool UbiClients::SendAccountRequest5d()
{
    return Accounts->SendRequest5d();
}

// UbiClients::SendAccountRequest13
bool UbiClients::SendAccountRequest13( const char* Text )
{
    return Accounts->SendRequest13( Text );
}

// UbiClients::SendAccountRequest62
bool UbiClients::SendAccountRequest62( const char* First, const char* Second, const char* Third,
    const char* Fourth, const char* Fifth )
{
    return Accounts->SendRequest62( First, Second, Third, Fourth, Fifth );
}

// UbiClients::SendAccountRequest01
bool UbiClients::SendAccountRequest01( const char* First, const char* Second, const char* Third,
    const char* Fourth, const char* Fifth, const char* Sixth, const char* Seventh )
{
    return Accounts->SendRequest01( First, Second, Third, Fourth, Fifth, Sixth, Seventh );
}

// UbiClients::SendAccountRequestde
bool UbiClients::SendAccountRequestde( const char* Text )
{
    return Accounts->SendRequestde( Text );
}

// UbiClients::SendQueryRequest5c
bool UbiClients::SendQueryRequest5c()
{
    return Queries->SendRequest5c();
}

// UbiClients::SendQueryRequest4b
bool UbiClients::SendQueryRequest4b( const char* First, const char* Second, int Number )
{
    return Queries->SendRequest4b( First, Second, Number );
}

// UbiClients::SendQueryRequest4c
bool UbiClients::SendQueryRequest4c( const char* Text )
{
    return Queries->SendRequest4c( Text );
}

// UbiClients::SendQueryRequest5b
bool UbiClients::SendQueryRequest5b( const char* Text, const void* Block, int BlockSize )
{
    return Queries->SendRequest5b( Text, Block, BlockSize );
}

// UbiClients::ConfirmLobbyServer
bool UbiClients::ConfirmLobbyServer( int ServerId )
{
    return Lobby->ConfirmServer( ServerId );
}

// UbiClients::CloseLobby
bool UbiClients::CloseLobby()
{
    return Lobby->OnRouterLost();
}

// UbiClients::SendLobbyRequest17
bool UbiClients::SendLobbyRequest17( int RoomId, int ServerId, const char* Text, int Number )
{
    return Lobby->SendRequest17( RoomId, ServerId, Text, Number );
}

// UbiClients::SendLobbyRequest08
bool UbiClients::SendLobbyRequest08( int RoomId, int ServerId )
{
    return Lobby->SendRequest08( RoomId, ServerId );
}

// UbiClients::SendLobbyRequest11
bool UbiClients::SendLobbyRequest11( int RoomId, int ServerId, int Number )
{
    return Lobby->SendRequest11( RoomId, ServerId, Number );
}

// UbiClients::SendLobbyRequest2d
bool UbiClients::SendLobbyRequest2d( int RoomId, int ServerId )
{
    return Lobby->SendRequest2d( RoomId, ServerId );
}

// UbiClients::SendLobbyRequest2c
bool UbiClients::SendLobbyRequest2c( int RoomId, int ServerId )
{
    return Lobby->SendRequest2c( RoomId, ServerId );
}

// UbiClients::SendLobbyRequest46
bool UbiClients::SendLobbyRequest46( int RoomId, int ServerId )
{
    return Lobby->SendRequest46( RoomId, ServerId );
}

// UbiClients::SendLobbyRequest0a
bool UbiClients::SendLobbyRequest0a( int RoomId, int ServerId, const char* First, const char*
    Second )
{
    return Lobby->SendRequest0a( RoomId, ServerId, First, Second );
}

// UbiClients::SendLobbyRequest23
bool UbiClients::SendLobbyRequest23( int RoomId, int ServerId )
{
    return Lobby->SendRequest23( RoomId, ServerId );
}

// UbiClients::SendLobbyRequest22
bool UbiClients::SendLobbyRequest22( int RoomId, int ServerId )
{
    return Lobby->SendRequest22( RoomId, ServerId );
}

// UbiClients::SendLobbyRequest0f
bool UbiClients::SendLobbyRequest0f( int RoomId, int ServerId )
{
    return Lobby->SendRequest0f( RoomId, ServerId );
}

// UbiClients::SendLobbyRequest09
bool UbiClients::SendLobbyRequest09( int RoomId, int ServerId, int Number )
{
    return Lobby->SendRequest09( RoomId, ServerId, Number );
}

// UbiClients::SendLobbyRequest24
bool UbiClients::SendLobbyRequest24( int RoomId, int ServerId, const char* First, const char*
    Second )
{
    return Lobby->SendRequest24( RoomId, ServerId, First, Second );
}

// UbiClients::SendLobbyRequest28
bool UbiClients::SendLobbyRequest28( int RoomId, int ServerId, const char* Text )
{
    return Lobby->SendRequest28( RoomId, ServerId, Text );
}

// UbiClients::SendLobbyRequest2a
bool UbiClients::SendLobbyRequest2a( const void* Block, int BlockSize )
{
    return Lobby->SendRequest2a( Block, BlockSize );
}

// UbiClients::SendLobbyRequest6a
bool UbiClients::SendLobbyRequest6a( const char* Text )
{
    return Lobby->SendRequest6a( Text );
}

// UbiClients::SendLobbyRequest6d
bool UbiClients::SendLobbyRequest6d( const char* Text )
{
    return Lobby->SendRequest6d( Text );
}

// UbiClients::OpenLadders
bool UbiClients::OpenLadders( const char* Language )
{
    return Services->OpenLadders( Language );
}

// UbiClients::SendLadderRequest
int UbiClients::SendLadderRequest()
{
    return Services->SendLadderRequest();
}

// UbiClients::AskLadderPlayer
bool UbiClients::AskLadderPlayer( const char* PlayerName, int Count )
{
    return Services->AskLadderPlayer( PlayerName, Count );
}

// UbiClients::AskLadderRange
bool UbiClients::AskLadderRange( int First, int Count )
{
    return Services->AskLadderRange( First, Count );
}

// UbiClients::SetLadderFields
bool UbiClients::SetLadderFields( const char** FieldNames, unsigned int Count )
{
    return Services->SetLadderFields( FieldNames, Count );
}

// UbiClients::GetLadderSize
bool UbiClients::GetLadderSize( unsigned int RequestId, int* Size )
{
    return Services->GetLadderSize( RequestId, Size );
}

// UbiClients::GetLadderResultCount
bool UbiClients::GetLadderResultCount( unsigned int RequestId, int* Count )
{
    return Services->GetResultCount( RequestId, Count );
}

// UbiClients::SeekLadderResult
bool UbiClients::SeekLadderResult( unsigned int RequestId, unsigned int Index )
{
    return Services->SeekResult( RequestId, Index );
}

// UbiClients::NextLadderResult
bool UbiClients::NextLadderResult( unsigned int RequestId )
{
    return Services->NextResult( RequestId );
}

// UbiClients::GetLadderResultNumber
bool UbiClients::GetLadderResultNumber( unsigned int RequestId, const char* Name, int* Value )
{
    return Services->GetResultNumber( RequestId, Name, Value );
}

// UbiClients::GetLadderResultText
bool UbiClients::GetLadderResultText( unsigned int RequestId, const char* Name, char* Value )
{
    return Services->GetResultText( RequestId, Name, Value );
}

// UbiClients::DropLadderResults
void UbiClients::DropLadderResults( unsigned int RequestId )
{
    Services->DropResults( RequestId );
}

// UbiClients::SetLadderCallbacks
bool UbiClients::SetLadderCallbacks( clLadderQueryCallbacks* Callbacks )
{
    return Services->SetLadderCallbacks( static_cast<clLadderQueryCB*>( Callbacks ) );
}

// UbiClients::OpenAlgorithms
int UbiClients::OpenAlgorithms( const char* InName )
{
    return Services->OpenAlgorithms( InName );
}
