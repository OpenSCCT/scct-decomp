// udp_transport.h -- sends and receives the packets of all streams through sockets for datagrams, from UDPTransport.cpp
// VIEW: takes the place of packet.h and packet_socket.h, to be joined with both and with root_transport.h
#ifndef CAMPAIGN_QUAZAL_UDP_TRANSPORT_H
#define CAMPAIGN_QUAZAL_UDP_TRANSPORT_H

#define CAMPAIGN_QUAZAL_PACKET_H            // this header takes the place of both
#define CAMPAIGN_QUAZAL_PACKET_SOCKET_H
#define CAMPAIGN_QUAZAL_CRITICAL_SECTION_OBJECT_H       // critical_section.h declares the same lock

#include <functional>
#include <map>

#include "station_url_class.h"

#include "buffer.h"
#include "critical_section.h"
#include "emulation_device.h"
#include "inet_address.h"
#include "io_completion_notifier.h"
#include "job_scheduler.h"
#include "log.h"
#include "mem_allocator.h"
#include "object_thread.h"
#include "performance_profile.h"
#include "reference_counted.h"
#include "result.h"
#include "transport_counters.h"
#include "udp_socket.h"
#include "water_mark.h"

namespace Quazal {

class UDPTransport;

// An address of the Internet protocol that can be changed. The names are invented.
class PortAddress : public InetAddress {
public:
    void SetHost(unsigned int host);                                                    // 0x4ad070
    void SetPort(unsigned short port);                                                  // 0x4ad0d0
};

// One of the ports that share a socket, with the kind of stream in the upper half. The names are invented.
class VirtualPort {
public:
    // The kind of stream. The width of the enumeration shows in the stack of the functions that take it.
    enum StreamType { STREAM_TYPE_FIRST = 0, STREAM_TYPE_LAST = 15 };

    VirtualPort() {}
    VirtualPort(StreamType streamType, unsigned char port)                              // 0x4c87f0
    {
        m_value = (streamType << 4) | port;
    }

    int operator>(const VirtualPort &other) const { return other.m_value < m_value; }   // 0x4c8840

    unsigned int GetPort() const { return m_value & 0xf; }                              // 0x4c8820
    unsigned char GetValue() const { return m_value; }

private:
    unsigned char m_value;          // +0x00
};

#pragma pack(push, 4)

// The names of the members are invented.
class Packet : public ReferenceCounted {
public:
    virtual ~Packet();                                                                  // slot 0

    Buffer *GetPayload() const;                                                         // 0x4e0540
    VirtualPort GetDestination() const;                                                 // 0x4e0550
    void SetSource(VirtualPort port);                                                   // 0x4e0560
    VirtualPort GetSource() const;                                                      // 0x4e0570
    InetAddress *GetAddress();                                                          // 0x4e0580
    void SetTime(Time time);                                                            // 0x4e0630
    void SetDestination(VirtualPort port);                                              // 0x4e07a0

    unsigned int unk_08[0x2a];
    unsigned short m_port;          // +0xb0: the socket's port
    Packet *m_pNext;                // +0xb4: in one of the two queues of the transport
};

#pragma pack(pop)

// A packet on its way out. The names are invented.
class PacketOut : public Packet {
};

// A packet that waits in one of the emulation devices. The names are invented.
class EmulatedPacket : public ReferenceCounted {
public:
    EmulatedPacket(Packet *packet, unsigned short port, UDPTransport *transport);       // 0x4e5d90
    virtual ~EmulatedPacket();                                                          // slot 0

    Packet *GetPacket() const { return m_pPacket; }
    unsigned short GetPort() const { return m_port; }

private:
    unsigned int unk_08;            // +0x08
    Packet *m_pPacket;              // +0x0c
    unsigned short m_port;          // +0x10
    UDPTransport *m_pTransport;     // +0x14
};

// QueuingSocket.cpp names the class. The names of its members are invented.
class QueuingSocket : public UDPSocket {
public:
    QueuingSocket(IOCompletionNotifier *notifier, int arg);                             // 0x4e54a0
    ~QueuingSocket();                                                                   // 0x4e5500

    bool Open(InetAddress *address, unsigned short *port);                              // 0x4e52d0
    bool Send(Packet *packet);                                                          // 0x4e5320
    bool HasReceived() const;                                                           // 0x4e53b0
    bool HasSent() const;                                                               // 0x4e53d0
    int Receive(unsigned int maximumSize);                                              // 0x4e53f0
    unsigned int FinishSending();                                                       // 0x4e5570
    Packet *FinishReceiving();                                                          // 0x4e5640

    void SetMaximumSize(unsigned int size) { unk_90 = size; }
    int GetArgument() const { return (int)unk_04; }
    InetAddress *GetAddress();                                                          // 0x4e62f0
    bool IsSending() const { return m_bSending; }                                       // 0x4c88b0
    SOCKET GetSocket() const { return m_socket; }                                       // 0x4c8870
    void AddUse() { ++m_useCount; }                                                     // 0x4c88c0
    void RemoveUse() { --m_useCount; }                                                  // 0x4c88d0
    int GetUseCount() const { return m_useCount; }                                      // 0x4c88e0
    void SetTransport(UDPTransport *transport) { m_pTransport = transport; }            // 0x4c88a0

private:
    IOCompletion *m_pReceiving;     // +0x94
    IOCompletion *m_pSending;       // +0x98
    IOCompletionNotifier *m_pNotifier;      // +0x9c
    bool m_bSending;                // +0xa0
    bool m_bReceiving;              // +0xa1
    InetAddress m_sender;           // +0xa4
    int m_useCount;                 // +0x124
    UDPTransport *m_pTransport;     // +0x128
};

// VIEW: to be joined with transport_counters.h, whose class does not say that it has the memory functions of RootObject
class AllocatedCounters : public TransportCounters {
public:
    static void *operator new(size_t size, const wchar_t *file, unsigned int line)
    {
        return RootObject::operator new(size, file, line);
    }
    static void operator delete(void *block) { RootObject::operator delete(block); }
};

// What takes the packets of one virtual port. The names are invented.
class TransportStream : public RootObject {
public:
    virtual ~TransportStream();                                                         // slot 0
    virtual bool Deliver(unsigned short port, unsigned char sourcePort, Packet *packet);        // slot 1
    virtual void Update();                                                              // slot 2
};

// VIEW: part of InputEmulationDevice, to be joined with emulation_device.h
// InputEmulationDevice.cpp names the class. The names of its members are invented.
class InputEmulationDevice : public EmulationDevice {
public:
    InputEmulationDevice();                                                             // 0x4c8590
    virtual ~InputEmulationDevice();                                                    // slot 0: 0x4c85c0

    float GetDropRate() const;                                                          // 0x4c8670

private:
    unsigned int unk_24;            // +0x24
    float m_dropRate;               // +0x28
    unsigned int unk_2c;            // +0x2c
    unsigned int unk_30;            // +0x30
};

// GetRandomNumber -- a number between 0 and the limit. The name is invented.
float GetRandomNumber(float limit);                                                     // 0x498210

// Changes the ports and addresses of packets to imitate an address translation. The names are invented.
class TranslationEmulator : public RootObject {
public:
    virtual ~TranslationEmulator();                                                     // slot 0
    virtual unsigned short GetInnerPort(unsigned short port);                           // slot 1
    virtual unsigned short GetOuterPort(unsigned short port);                           // slot 2
    virtual bool BlocksSending(StationURL *url);                                        // slot 3
    virtual bool BlocksReceiving(StationURL *url);                                      // slot 4
};

// Takes data that is no packet of this library. The names are invented.
class ForeignDataHandler : public RootObject {
public:
    virtual ~ForeignDataHandler();                                                      // slot 0
    virtual bool Handle(Buffer *data, StationURL *sender);                              // slot 1
};

// One address of this computer. The names are invented.
class NetworkInterface {
public:
    unsigned int GetAddress() const;                                                    // 0x4e5cb0
    unsigned int GetFlags() const;                                                      // 0x4e5ce0

private:
    unsigned int unk_00[5];
};

// InterfaceTable.cpp names the class. The names of its members are invented.
class InterfaceTable {
public:
    enum { FLAG_LOOPBACK = 4 };

    InterfaceTable();                                                                   // 0x4e5800
    ~InterfaceTable();                                                                  // 0x4e5a70

    unsigned int GetCount() const;                                                      // 0x4e5810
    NetworkInterface *Get(unsigned int index);                                          // 0x4e5820
    bool Fill();                                                                        // 0x4e58d0
    unsigned int GetLoopbackCount();                                                    // 0x4e5a30

private:
    unsigned int m_count;           // +0x00
    NetworkInterface *m_interfaces; // +0x04
};

// What sends and receives packets. The names are invented.
class Transport : public RootObject {
public:
    Transport();                                                                        // 0x49aff0
    virtual ~Transport();                                                               // slot 0: 0x49ad00
    virtual Result Start() = 0;                                                         // slot 1
    virtual bool AddStream(TransportStream *stream, VirtualPort::StreamType streamType, unsigned char port,
        unsigned char *usedPort) = 0;                                                   // slot 2
    virtual bool RemoveStream(VirtualPort::StreamType streamType, unsigned char port) = 0;        // slot 3
    virtual unsigned int GetStreamCount() = 0;                                          // slot 4
    virtual bool Open(unsigned short port, unsigned short *usedPort, bool isPublic, int arg) = 0;   // slot 5
    virtual bool Close(unsigned short port) = 0;                                        // slot 6
    virtual unsigned int GetSocketCount() = 0;                                          // slot 7
    virtual bool Send(unsigned short port, VirtualPort::StreamType streamType, unsigned char sourcePort,
        unsigned char destinationPort, Packet *packet) = 0;                             // slot 8
    virtual unsigned int GetAddressCount() = 0;                                         // slot 9
    virtual unsigned int GetAddress(unsigned int index) = 0;                            // slot 10
    virtual SOCKET GetSocket() = 0;                                                     // slot 11

    EmulationDevice *GetOutputEmulation() const;                                        // 0x49a530
    EmulationDevice *GetInputEmulation() const;                                         // 0x49a540
    TranslationEmulator *GetTranslation() const;                                        // 0x49a550
    void RemoveTranslation(TranslationEmulator *translation);                           // 0x49ae80

protected:
    unsigned int unk_04;            // +0x04
    unsigned int m_maximumPacketSize;       // +0x08
    unsigned int m_waitTime;        // +0x0c: milliseconds
    bool m_bSendAtOnce;             // +0x10
    TransportCounters *m_pCounters; // +0x14
    EmulationDevice *m_pOutput;     // +0x18
    InputEmulationDevice *m_pInput; // +0x1c
    TranslationEmulator *m_pTranslation;    // +0x20
    unsigned short m_port;          // +0x24
    List<ForeignDataHandler *> m_handlers;  // +0x28
};

#pragma pack(push, 4)

// UDPTransport.cpp and its texts name the class and TransportJob. The names of the other members are invented.
class UDPTransport : public Transport {
public:
    UDPTransport();                                                                     // 0x4ccf00
    virtual ~UDPTransport();                                                            // slot 0: 0x4cc700
    virtual Result Start();                                                             // slot 1: 0x4cc170
    virtual bool AddStream(TransportStream *stream, VirtualPort::StreamType streamType, unsigned char port,
        unsigned char *usedPort);                                                       // slot 2: 0x4cc9f0
    virtual bool RemoveStream(VirtualPort::StreamType streamType, unsigned char port);            // slot 3: 0x4cc250
    virtual unsigned int GetStreamCount();                                              // slot 4: 0x4ca000
    virtual bool Open(unsigned short port, unsigned short *usedPort, bool isPublic, int arg);   // slot 5: 0x4ccbf0
    virtual bool Close(unsigned short port);                                            // slot 6: 0x4cc2f0
    virtual unsigned int GetSocketCount();                                              // slot 7: 0x4ca060
    virtual bool Send(unsigned short port, VirtualPort::StreamType streamType, unsigned char sourcePort,
        unsigned char destinationPort, Packet *packet);                                 // slot 8: 0x4ca6a0
    virtual unsigned int GetAddressCount();                                             // slot 9: 0x4c8a70
    virtual unsigned int GetAddress(unsigned int index);                                // slot 10: 0x4c8ad0
    virtual SOCKET GetSocket();                                                         // slot 11: 0x4ca350

    void TransportJob();                                                                // 0x4cb650
    void RunThread(void *unread);                                                       // 0x4cb4e0
    bool HandleForeignData(Buffer *data, InetAddress *sender);                          // 0x4ca1e0
    void SendWaitingPackets();                                                          // 0x4ca370
    void DeliverWaitingPackets();                                                       // 0x4ca8a0
    void HandleCompletions();                                                           // 0x4cb350
    void StartWork();                                                                   // 0x4cbb20

private:
    typedef std::map<unsigned short, QueuingSocket *, std::less<unsigned short>,
        MemAllocator<std::pair<const unsigned short, QueuingSocket *> > > SocketMap;
    typedef std::map<VirtualPort, TransportStream *, std::greater<VirtualPort>,
        MemAllocator<std::pair<const VirtualPort, TransportStream *> > > StreamMap;

    bool Append(CriticalSection *lock, Packet **first, Packet **last, Packet *packet);  // 0x4c89f0
    QueuingSocket *FindSocket(unsigned short port);                                     // 0x4ca0c0
    TransportStream *FindStream(VirtualPort port);                                      // 0x4ca150
    void Deliver(unsigned short port, VirtualPort destination, Packet *packet);         // 0x4ca540
    bool OpenSocket(unsigned short port, unsigned short *usedPort, int arg);            // 0x4ccae0

    ObjectThreadRoot *m_pThread;    // +0x38
    Job *m_pJob;                    // +0x3c
    SocketMap m_sockets;            // +0x40
    StreamMap m_streams;            // +0x4c
    IOCompletionNotifier m_notifier;        // +0x58
    bool m_bStopping;               // +0x84
    InterfaceTable m_interfaces;    // +0x88
    Packet *m_pFirstOutgoing;       // +0x90
    Packet *m_pLastOutgoing;        // +0x94
    Packet *m_pFirstIncoming;       // +0x98
    Packet *m_pLastIncoming;        // +0x9c
    CriticalSection m_incomingLock; // +0xa0
    CriticalSection m_outgoingLock; // +0xa4
    PerformanceProfile m_profile;   // +0xa8
    unsigned int m_context;         // +0xe0
    WaterMark m_outgoingCount;      // +0xe4
    WaterMark m_incomingCount;      // +0x108
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_UDP_TRANSPORT_H
