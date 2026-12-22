// versus_ubi_datagram_link_close.cpp -- closing the socket a connection sends datagrams with

#include "versus_ubi_datagram_socket.h"

// FAKEMATCH: the original is a member of UbiDatagramSocket itself, which its header does not
// declare.
class UbiDatagramSocketWithClose : public UbiDatagramSocket {
public:
    bool Close();
};

// UbiDatagramSocket::Close
bool UbiDatagramSocketWithClose::Close()
{
    Socket.Close();
    return true;
}
