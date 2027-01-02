// inet_address.h -- an address of the Internet protocol for the sockets of the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_INET_ADDRESS_H
#define CAMPAIGN_QUAZAL_INET_ADDRESS_H

struct sockaddr;

namespace Quazal {

// The names of the class and of its members are invented.
class InetAddress {
public:
    InetAddress();                                                                          // 0x4ad2c0
    ~InetAddress();                                                                         // 0x4acf90
    InetAddress &operator=(const InetAddress &other);                                       // 0x4ad230
    bool GetText(wchar_t *text, int length) const;                                          // 0x4ad090
    unsigned int GetHost() const;                                                           // 0x4ad080
    unsigned short GetPort() const;                                                         // 0x4ad0f0
    sockaddr *GetSocketAddress() { return (sockaddr *)m_address; }
    const sockaddr *GetSocketAddress() const { return (const sockaddr *)m_address; }

private:
    unsigned int m_address[0x20];   // +0x00: what the functions of Windows take
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_INET_ADDRESS_H
