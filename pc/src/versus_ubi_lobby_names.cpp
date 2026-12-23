// versus_ubi_lobby_names.cpp -- the names the ubi.com lobby client picks rooms by

#include "versus_ubi_lobby_client.h"

// LobbyClient::HasName
bool LobbyClient::HasName( const char* Name )
{
    if ( Names.size() == 0 ) {
        return true;
    }

    clDataText Key( Name );
    ExtAlloc::set<clDataText>::iterator Found = Names.find( Key );

    if ( Found != Names.end() ) {
        return true;
    }
    return false;
}

// LobbyClient::SetNames
void LobbyClient::SetNames( const char* Text )
{
    char Copy[0x400];

    strncpy( Copy, Text, 0x3ff );
    Names.clear();

    char* Token = strtok( Copy, "|;, \t\n" );

    while ( Token != 0 ) {
        clDataText Name( Token );

        Names.insert( Name );
        Token = strtok( 0, "|;, \t\n" );
    }
}
