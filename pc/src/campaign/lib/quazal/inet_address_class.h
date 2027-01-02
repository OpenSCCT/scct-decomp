// inet_address_class.h -- an address of the Internet protocol with its members
// VIEW: InetAddress with all its members, to be joined with inet_address.h
#ifndef CAMPAIGN_QUAZAL_INET_ADDRESS_CLASS_H
#define CAMPAIGN_QUAZAL_INET_ADDRESS_CLASS_H

#define CAMPAIGN_QUAZAL_INET_ADDRESS_H      // this header takes the place of the other one

#include <string.h>

// What the functions of Windows take and give, in network byte order where they say so.
struct HostEntry {
    char *h_name;
    char **h_aliases;
    short h_addrtype;
    short h_length;
    char **h_addr_list;
};

struct InternetHost {
    unsigned long S_addr;
};

extern "C" {
__declspec(dllimport) unsigned short __stdcall htons(unsigned short value);             // ordinal 9
__declspec(dllimport) unsigned long __stdcall inet_addr(const char *text);              // ordinal 11
__declspec(dllimport) char *__stdcall inet_ntoa(InternetHost host);                     // ordinal 12
__declspec(dllimport) unsigned long __stdcall ntohl(unsigned long value);               // ordinal 14
__declspec(dllimport) unsigned short __stdcall ntohs(unsigned short value);             // ordinal 15
__declspec(dllimport) HostEntry *__stdcall gethostbyname(const char *name);             // ordinal 52
}

namespace Quazal {

// An address as the sockets of Windows take it. InetAddress.cpp does not give its name: the names are invented.
class InetAddress {
public:
    // InetAddress -- no address yet.
    InetAddress()                                                                       // 0x4ad2c0
    {
        memset(&m_address, 0, sizeof(m_address));
        m_address.m_family = 2;
    }

    InetAddress(const wchar_t *text, unsigned short port);                              // 0x4ad300
    ~InetAddress();                                                                     // 0x4acf90

    bool SetHost(const wchar_t *text);                                                  // 0x4acfc0
    unsigned int GetHost() const;                                                       // 0x4ad080
    bool GetHostText(wchar_t *text, int length) const;                                  // 0x4ad090
    void SetRawPort(unsigned short port);                                               // 0x4ad0c0
    unsigned short GetPort() const;                                                     // 0x4ad0f0
    bool GetPortText(wchar_t *text, int unread) const;                                  // 0x4ad100
    __int64 GetKey() const;                                                             // 0x4ad130
    bool operator<(const InetAddress &other) const;                                     // 0x4ad150
    bool operator==(const InetAddress &other) const;                                    // 0x4ad1c0
    void GetText(wchar_t *text) const;                                                  // 0x4ad250
    void SetToThisComputer();                                                           // 0x4ad330
    void Trace(int unread) const;                                                       // 0x4ad340

private:
    struct Address {
        unsigned short m_family;    // +0x00: 2 for the Internet
        unsigned short m_port;      // +0x02: in network byte order
        unsigned int m_host;        // +0x04: in network byte order
        unsigned int unk_08[2];     // +0x08
    };

    Address m_address;              // +0x00
    unsigned int unk_10[0x1c];      // +0x10
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_INET_ADDRESS_CLASS_H
