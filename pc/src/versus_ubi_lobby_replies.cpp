// versus_ubi_lobby_replies.cpp -- the lobby client hands messages to the game's callbacks

#include "versus_ubi_lobby_client.h"

// LobbyClient::OnMessage15
bool LobbyClient::OnMessage15()
{
    unsigned char Result;
    int Error;

    if ( ReadAnswer15( &Result, &Error ) ) {
        Callbacks->OnLobby00( Result, Error );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage09
bool LobbyClient::OnMessage09()
{
    unsigned char Result;
    int Error;
    int Number;

    if ( ReadAnswer09( &Result, &Error, &Number ) ) {
        Callbacks->OnLobby10( Result, Error, Number );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage0c
bool LobbyClient::OnMessage0c()
{
    unsigned char Result;
    int Error;
    char Text[0x21];
    int First;
    int Second;

    if ( ReadAnswer0c( &Result, &Error, Text, &First, &Second ) ) {
        Callbacks->OnLobby03( Result, Error, Text, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage37
bool LobbyClient::OnMessage37()
{
    int First;
    int Second;

    if ( ReadAnswer37( &First, &Second ) ) {
        Callbacks->OnLobby11( First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage11
bool LobbyClient::OnMessage11()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;

    if ( ReadAnswer11( &Result, &Error, &First, &Second ) ) {
        Callbacks->OnLobby14( Result, Error, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage1b
bool LobbyClient::OnMessage1b()
{
    unsigned char Result;
    int Error;
    char Text[0x10];
    int First;
    int Second;

    if ( ReadAnswer1b( &Result, &Error, Text, &First, &Second ) ) {
        Callbacks->OnLobby15( Result, Error, Text, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage0a
bool LobbyClient::OnMessage0a()
{
    unsigned char Result;
    int Error;
    char Text[0x10];
    int First;
    int Second;

    if ( ReadAnswer0a( &Result, &Error, Text, &First, &Second ) ) {
        Callbacks->OnLobby19( Result, Error, Text, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage3d
bool LobbyClient::OnMessage3d()
{
    int First;
    int Second;
    char Text[0x401];

    if ( ReadAnswer3d( &First, &Second, Text ) ) {
        Callbacks->OnLobby18( First, Second, Text );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage0e
bool LobbyClient::OnMessage0e()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;
    int Third;

    if ( ReadAnswer0e( &Result, &Error, &First, &Second, &Third ) ) {
        Callbacks->OnLobby20( Result, Error, First, Second, Third );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage08
bool LobbyClient::OnMessage08()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;

    if ( ReadAnswer08( &Result, &Error, &First, &Second ) ) {
        Callbacks->OnLobby22( Result, Error, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage39
bool LobbyClient::OnMessage39()
{
    int First;
    int Second;
    int Third;

    if ( ReadAnswer39( &First, &Second, &Third ) ) {
        Callbacks->OnLobby23( First, Second, Third );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage3e
bool LobbyClient::OnMessage3e()
{
    int First;
    int Second;
    int Third = 0;

    if ( ReadAnswer3e( &First, &Second, &Third ) ) {
        Callbacks->OnLobby24( First, Second, Third );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage1f
bool LobbyClient::OnMessage1f()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;

    if ( ReadAnswer1f( &Result, &Error, &First, &Second ) ) {
        Callbacks->OnLobby25( Result, Error, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage1e
bool LobbyClient::OnMessage1e()
{
    unsigned char Result;
    int Error;
    int Number;

    if ( ReadAnswer1e( &Result, &Error, &Number ) ) {
        Callbacks->OnLobby26( Result, Error, Number );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage0f
bool LobbyClient::OnMessage0f()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;

    if ( ReadAnswer0f( &Result, &Error, &First, &Second ) ) {
        Callbacks->OnLobby28( Result, Error, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage21
bool LobbyClient::OnMessage21()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;

    if ( ReadAnswer21( &Result, &Error, &First, &Second ) ) {
        Callbacks->OnLobby29( Result, Error, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage29
bool LobbyClient::OnMessage29()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;

    if ( ReadAnswer29( &Result, &Error, &First, &Second ) ) {
        Callbacks->OnLobby32( Result, Error, First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage24
bool LobbyClient::OnMessage24()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;
    char Text[0x10];

    if ( ReadAnswer24( &Result, &Error, &First, &Second, Text ) ) {
        Callbacks->OnLobby33( Result, Error, First, Second, Text );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage28
bool LobbyClient::OnMessage28()
{
    unsigned char Result;
    int Error;
    int First;
    int Second;
    char Text[0x10];

    if ( ReadAnswer28( &Result, &Error, &First, &Second, Text ) ) {
        Callbacks->OnLobby34( Result, Error, First, Second, Text );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage41
bool LobbyClient::OnMessage41()
{
    int First;
    int Second;

    if ( ReadAnswer41( &First, &Second ) ) {
        Callbacks->OnLobby37( First, Second );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage06
bool LobbyClient::OnMessage06()
{
    int Number = 0;

    if ( ReadAnswer06( &Number ) ) {
        Callbacks->OnLobby38( Number );
        return true;
    }
    return false;
}

// LobbyClient::OnMessage2a
bool LobbyClient::OnMessage2a()
{
    unsigned char Result;
    int Error;

    if ( ReadAnswer2a( &Result, &Error ) ) {
        Callbacks->OnLobby39( Result, Error );
        return true;
    }
    return false;
}
