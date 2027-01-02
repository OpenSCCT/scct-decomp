// packet.h -- the packets that the reliable transport of the Quazal Net-Z library sends and receives
#ifndef CAMPAIGN_QUAZAL_PACKET_H
#define CAMPAIGN_QUAZAL_PACKET_H

#include "buffer.h"
#include "inet_address.h"
#include "net_time.h"
#include "reference_counted.h"
#include "sequence_number.h"

namespace Quazal {

class PRUDPEndPoint;
class ResendTimeout;

#pragma pack(push, 4)

// One of the ports that share a socket, with the kind of stream in the upper half. The names are invented.
class VirtualPort {
public:
    VirtualPort() {}
    VirtualPort(const VirtualPort &other) : m_value(other.m_value) {}

    unsigned int GetStreamType() const { return m_value >> 4; }                             // 0x4e0990

private:
    unsigned char m_value;          // +0x00
};

// PacketOut.cpp and PacketIn.cpp name the derived classes; the log gives the types. The other names are invented.
class Packet : public ReferenceCounted {
public:
    enum Type {
        TYPE_SYN = 0,
        TYPE_CONNECT = 1,
        TYPE_DATA = 2,
        TYPE_DISCONNECT = 3,
        TYPE_PING = 4,
        TYPE_USER = 5,
        TYPE_ACK = 6,
        TYPE_RESET = 7
    };
    enum Flag {
        FLAG_A = 0x08,
        FLAG_R = 0x10,
        FLAG_W = 0x20,
        FLAG_V = 0x80
    };
    enum { HEADER_SIZE = 0x10 };

    static unsigned short GetHeaderSize();                                                  // 0x4e0690

    Packet();                                                                               // 0x4e0700
    virtual ~Packet();                                                                      // slot 0: 0x4e0750

    bool SetPayload(Buffer *payload);                                                       // 0x4e0530
    Buffer *GetPayload() const;                                                             // 0x4e0540
    VirtualPort GetDestination() const;                                                     // 0x4e0550
    void SetSource(VirtualPort port);                                                       // 0x4e0560
    VirtualPort GetSource() const;                                                          // 0x4e0570
    const InetAddress &GetAddress() const;                                                  // 0x4e0580
    void SetAddress(const InetAddress &address);                                            // 0x4e0590
    void SetType(unsigned char type);                                                       // 0x4e05a0
    unsigned char GetType() const;                                                          // 0x4e05b0
    void SetFragmentId(unsigned char id);                                                   // 0x4e05c0
    unsigned char GetFragmentId() const;                                                    // 0x4e05d0
    void SetFlag(unsigned char flag);                                                       // 0x4e05e0
    void ClearFlag(unsigned char flag);                                                     // 0x4e0600
    bool HasFlag(unsigned char flag) const;                                                 // 0x4e0620
    void SetTime(Time time);                                                                // 0x4e0630
    Time GetTime() const;                                                                   // 0x4e0650
    unsigned short GetSize() const                                                          // 0x4e06a0
    {
        if (m_pPayload != 0) {
            return (unsigned short)(m_pPayload->GetSize() + HEADER_SIZE);
        }
        return HEADER_SIZE;
    }
    void SetSequenceId(SequenceNumber id);                                                  // 0x4e0780
    SequenceNumber GetSequenceId() const;                                                   // 0x4e0790
    void SetDestination(VirtualPort port);                                                  // 0x4e07a0
    void Trace(unsigned int kinds) const;                                                   // 0x4e07b0
    void SetSessionId(unsigned char id) { m_sessionId = id; }                               // 0x4e75e0
    unsigned char GetSessionId() const { return m_sessionId; }
    void SetSignature(unsigned int signature) { m_signature = signature; }
    void SetConnectionSignature(unsigned int signature) { m_connectionSignature = signature; }
    unsigned int GetConnectionSignature() const { return m_connectionSignature; }

protected:
    VirtualPort m_source;           // +0x08
    VirtualPort m_destination;      // +0x09
    unsigned char m_typeAndFlags;   // +0x0a: the type in the lowest three bits
    unsigned char m_sessionId;      // +0x0b
    unsigned int m_signature;       // +0x0c
    SequenceNumber m_sequenceId;    // +0x10
    unsigned int m_connectionSignature;     // +0x14: only in the packets that open a connection
    unsigned char m_fragmentId;     // +0x18: only in the packets with data
    Buffer *m_pPayload;             // +0x1c
    InetAddress m_address;          // +0x20
    unsigned int unk_a0;            // +0xa0
    Time m_time;                    // +0xa4
    unsigned int unk_ac;            // +0xac
    unsigned int unk_b0;            // +0xb0
    unsigned int unk_b4;            // +0xb4
};

// PacketOut.cpp names the class. The names of its members are invented.
class PacketOut : public Packet {
public:
    PacketOut(PRUDPEndPoint *endPoint, unsigned char type, unsigned char flags, Buffer *payload);   // 0x4e09a0
    virtual ~PacketOut();                                                                   // slot 0: 0x4e0ad0

    ResendTimeout *GetResendTimeout() const;                                                // 0x4e0a90
    void CountResend();                                                                     // 0x4e0aa0
    unsigned short GetResendCount() const;                                                  // 0x4e0ab0
    PRUDPEndPoint *GetEndPoint() const;                                                     // 0x4e0ac0
    bool Write(Buffer *data);                                                               // 0x4e0b50

private:
    ResendTimeout *m_pResendTimeout;        // +0xb8: only for a packet that has to be acknowledged
    PRUDPEndPoint *m_pEndPoint;     // +0xbc
    unsigned short m_resendCount;   // +0xc0
    Time m_sendTime;                // +0xc4
};

// PacketIn.cpp names the class. The names of its members are invented.
class PacketIn : public Packet {
public:
    PacketIn();                                                                             // 0x4ebc50
    virtual ~PacketIn();                                                                    // slot 0

    bool Read(Buffer *data);                                                                // 0x4ebcc0
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PACKET_H
