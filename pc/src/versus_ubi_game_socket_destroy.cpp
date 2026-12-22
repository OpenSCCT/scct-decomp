// versus_ubi_game_socket_destroy.cpp -- a socket of the game gives back its token

#include "versus_ubi_address_service.h"

// clGameSocket::~clGameSocket
clGameSocket::~clGameSocket()
{
    if ( Token != 0 ) {
        UbiRelease( Token );
    }
}
