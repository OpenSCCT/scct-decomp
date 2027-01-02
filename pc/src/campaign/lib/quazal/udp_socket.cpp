// udp_socket.cpp -- a socket of Windows for datagrams
#include "udp_socket.h"
#include "log.h"

namespace Quazal {

// UDPSocket::UDPSocket -- Create makes the socket.
UDPSocket::UDPSocket(unsigned int arg)
{
    unk_04 = arg;
    m_socket = INVALID_SOCKET;
    m_state = STATE_CLOSED;
    unk_90 = 1000;
}

// UDPSocket::SetClosing -- the name is invented.
void UDPSocket::SetClosing()
{
    m_state = STATE_CLOSING;
}

// UDPSocket::Close -- the name is invented.
void UDPSocket::Close()
{
    if (m_state != STATE_CLOSED) {
        SetClosing();
        closesocket(m_socket);
        m_state = STATE_CLOSED;
    }
}

// UDPSocket::SetBlocking -- the name is invented.
bool UDPSocket::SetBlocking(bool bNonBlocking)
{
    unsigned long value = bNonBlocking;
    return !ioctlsocket(m_socket, FIONBIO, &value);
}

// UDPSocket::SetReuseAddress -- the name is invented.
bool UDPSocket::SetReuseAddress(unsigned int enable)
{
    if (setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, (const char *)&enable, 1) == SOCKET_ERROR) {
        return false;
    }
    return true;
}

// UDPSocket::SetDebug -- the name is invented.
bool UDPSocket::SetDebug(unsigned int enable)
{
    if (setsockopt(m_socket, SOL_SOCKET, 1, (const char *)&enable, 1) == SOCKET_ERROR) {
        return false;
    }
    return true;
}

// UDPSocket::SetBroadcast -- the name is invented.
bool UDPSocket::SetBroadcast(bool bEnable)
{
    int value = bEnable ? 1 : 0;
    if (setsockopt(m_socket, SOL_SOCKET, SO_BROADCAST, (const char *)&value, sizeof(value)) == SOCKET_ERROR) {
        return false;
    }
    return true;
}

// UDPSocket::~UDPSocket -- closes the socket.
UDPSocket::~UDPSocket()
{
    Close();
}

// UDPSocket::Create -- a socket that does not block and that may reach all stations of the network.
bool UDPSocket::Create()
{
    m_socket = WSASocketW(AF_INET, SOCK_DGRAM, IPPROTO_UDP, 0, 0, WSA_FLAG_OVERLAPPED);
    if (m_socket == INVALID_SOCKET) {
        Log::Printf(4, L"Error %d trying to create UDP socket", WSAGetLastError());
        return false;
    }
    SetBlocking(true);
    SetBroadcast(true);
    m_state = STATE_CREATED;
    return true;
}

// UDPSocket::Bind -- the address that the socket has got afterwards is kept.
bool UDPSocket::Bind(InetAddress *address)
{
    if (bind(m_socket, address->GetSocketAddress(), ADDRESS_SIZE) == SOCKET_ERROR) {
        return false;
    }
    m_state = STATE_BOUND;
    int size = ADDRESS_SIZE;
    getsockname(m_socket, address->GetSocketAddress(), &size);
    m_address = *address;
    return true;
}

// UDPSocket::SendTo -- starts to send a packet: 0, or -1 for an error. The name is invented.
int UDPSocket::SendTo(unsigned char *data, unsigned int size, InetAddress *address, IOCompletion *completion)
{
    completion->SetSending(true);
    completion->SetData(data, size);
    completion->SetAddress(address);
    completion->SetTransferred(0);
    int result = WSASendTo(m_socket, completion->GetBuffers(), 1, completion->GetTransferredCounter(), 0,
        address->GetSocketAddress(), ADDRESS_SIZE, completion->GetOverlapped(), 0);
    if (result == SOCKET_ERROR) {
        if (WSAGetLastError() == WSA_IO_PENDING) {
            completion->SetPending();
            return 0;
        }
        completion->SetError(WSAGetLastError());
        completion->SetComplete();
        return -1;
    }
    completion->SetError(0);
    completion->SetComplete();
    return 0;
}

// UDPSocket::ReceiveFrom -- starts to wait for a packet: 0, or -1 for an error. The name is invented.
int UDPSocket::ReceiveFrom(unsigned char *data, unsigned int size, InetAddress *address, IOCompletion *completion)
{
    completion->SetSending(false);
    completion->SetData(data, size);
    completion->SetAddress(address);
    completion->SetTransferred(0);
    m_addressSize = ADDRESS_SIZE;
    unsigned long flags = 0;
    int result = WSARecvFrom(m_socket, completion->GetBuffers(), 1, completion->GetTransferredCounter(), &flags,
        completion->GetAddress()->GetSocketAddress(), &m_addressSize, completion->GetOverlapped(), 0);
    if (result == SOCKET_ERROR) {
        if (WSAGetLastError() == WSA_IO_PENDING) {
            completion->SetPending();
            return 0;
        }
        WSAResetEvent(completion->GetEvent());
        completion->SetError(WSAGetLastError());
        completion->SetComplete();
        return -1;
    }
    WSAResetEvent(completion->GetEvent());
    completion->SetComplete();
    completion->SetError(0);
    return 0;
}

// UDPSocket::GetResult -- the error of a transfer that has come to its end, or 0. The name is invented.
int UDPSocket::GetResult(IOCompletion *completion)
{
    unsigned long flags;
    if (!WSAGetOverlappedResult(m_socket, completion->GetOverlapped(), completion->GetTransferredCounter(), 0, &flags)) {
        return WSAGetLastError();
    }
    return 0;
}

} // namespace Quazal
