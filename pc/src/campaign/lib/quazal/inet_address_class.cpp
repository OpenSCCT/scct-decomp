// inet_address_class.cpp -- addresses of the Internet protocol
#include "inet_address_class.h"

#include <stdio.h>
#include <wchar.h>

namespace Quazal {

int WidenText(const char *text, wchar_t *wide, int capacity);                           // 0x4bd810
int NarrowText(const wchar_t *wide, char *text, int capacity);                          // 0x4bd830

// InetAddress::SetHost -- takes an address as numbers, or looks the name of a computer up. The name is invented.
bool InetAddress::SetHost(const wchar_t *text)
{
    if (wcscmp(text, L"255.255.255.255") == 0) {
        m_address.m_host = 0xffffffff;
        return true;
    }
    char narrow[0x100];
    NarrowText(text, narrow, 0x100);
    m_address.m_host = inet_addr(narrow);
    if (m_address.m_host == 0xffffffff) {
        HostEntry *entry = gethostbyname(narrow);
        if (entry == 0) {
            return false;
        }
        m_address.m_host = *(unsigned int *)entry->h_addr_list[0];
    }
    return true;
}

// InetAddress::GetHost -- the address as a number. The name is invented.
unsigned int InetAddress::GetHost() const
{
    return ntohl(m_address.m_host);
}

// InetAddress::SetRawPort -- takes a port in network byte order. The name is invented.
void InetAddress::SetRawPort(unsigned short port)
{
    m_address.m_port = port;
}

// InetAddress::GetPort -- the port as a number. The name is invented.
unsigned short InetAddress::GetPort() const
{
    return ntohs(m_address.m_port);
}

// InetAddress::GetPortText -- the port as a text. The name is invented.
bool InetAddress::GetPortText(wchar_t *text, int unread) const
{
    swprintf(text, L"%d", GetPort());
    return true;
}

// InetAddress::GetKey -- the address and the port as one number. The name is invented.
__int64 InetAddress::GetKey() const
{
    __int64 key = m_address.m_host;
    key <<= 32;
    key |= (int)GetPort();
    return key;
}

// InetAddress::operator< -- orders addresses by their keys.
bool InetAddress::operator<(const InetAddress &other) const
{
    return GetKey() < other.GetKey();
}

// InetAddress::operator== -- whether the address and the port are the same.
bool InetAddress::operator==(const InetAddress &other) const
{
    return GetKey() == other.GetKey();
}

// InetAddress::GetText -- the address and the port as a text. The name is invented.
void InetAddress::GetText(wchar_t *text) const
{
    wchar_t host[0x80];
    WidenText(inet_ntoa(*(const InternetHost *)&m_address.m_host), host, 0x80);
    wchar_t port[0x10];
    swprintf(port, L"%d", GetPort());
    swprintf(text, L"%s:%s", host, port);
}

// InetAddress::InetAddress -- an address as a text and its port.
InetAddress::InetAddress(const wchar_t *text, unsigned short port)
{
    SetHost(text);
    m_address.m_port = htons(port);
}

// InetAddress::SetToThisComputer -- takes the address of this computer. The name is invented.
void InetAddress::SetToThisComputer()
{
    SetHost(L"localhost");
}

// InetAddress::Trace -- makes the text and drops it, as the release build does. The name is invented.
void InetAddress::Trace(int unread) const
{
    wchar_t text[0x80];
    GetText(text);
}

} // namespace Quazal
