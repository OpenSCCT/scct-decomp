// versus_ubi_datagram_link_close.cpp -- closing the socket a connection sends datagrams with

#include "versus_ubi_datagram_socket.h"

// UbiDatagramSocket::Close
bool UbiDatagramSocket::Close()
{
    Socket.Close();
    return true;
}
