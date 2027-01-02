// lan_session_discovery.cpp -- finds sessions in the local network, from LANSessionDiscovery.cpp
#include "station_address.h"

#include "session_discovery.h"

#include "checksum_algorithm.h"
#include "clock.h"
#include "encryption_algorithm.h"
#include "inet_address.h"
#include "instance_table.h"
#include "packet.h"

// VIEW: Message takes its memory from RootObject, to be joined with message.h
inline void *operator new(size_t size, const wchar_t *file, unsigned int line)
{
    return Quazal::RootObject::operator new(size, file, line);
}

namespace Quazal {

// VIEW: members of the library's network, to be joined with network.cpp. The names are invented.
namespace NetworkUse {
    void Start();                                                                       // 0x49b780
    void Stop();                                                                        // 0x49b4a0
}

// VIEW: members of InetAddress, to be joined with inet_address.h. The names are invented.
class InetAddressParts : public InetAddress {
public:
    void SetHost(unsigned long host);                                                   // 0x4ad050
    void SetPort(unsigned short port);                                                  // 0x4ad0d0
};

// VIEW: members of StationURL, to be joined with station_address.h. The names are invented.
class StationURLParts : public StationURL {
public:
    bool SetInetAddress(InetAddress *address);
    bool GetInetAddress(InetAddress *address) const;
};

// VIEW: Message takes its memory from RootObject, to be joined with message.h
class HeapMessage : public Message {
public:
    static void operator delete(void *block) { RootObject::operator delete(block); }
};

// FAKEMATCH: L"LANSessionDiscovery.cpp" once more; the original was built without the merging of equal texts
extern const wchar_t g_szLANSessionDiscovery2[];

class LANSessionDiscovery;

// VIEW: what takes packets that belong to no connection, to be joined with packet_handler.h. The names are invented.
class UserPacketHandler : public RootObject {
public:
    UserPacketHandler() : unk_04(0) {}
    virtual ~UserPacketHandler() {}                                                     // slot 0
    virtual bool Receive(int first, int second, Packet *packet) = 0;                    // slot 1
    virtual void unk_slot_2() {}                                                        // slot 2

protected:
    unsigned int unk_04;            // +0x04
};

// Hands the packets of the local network on. The names are invented.
class LANPacketHandler : public UserPacketHandler {
public:
    LANPacketHandler(LANSessionDiscovery *discovery);                                   // 0x4c3430
    virtual bool Receive(int first, int second, Packet *packet);                        // slot 1: 0x4c3460

private:
    LANSessionDiscovery *m_pDiscovery;      // +0x08
};

// VIEW: what the discovery asks of the transport, to be joined with root_transport.h. The names are invented.
class PacketTransport {
public:
    enum { PORT_DISCOVERY = 6, STREAM_DISCOVERY = 1 };

    virtual ~PacketTransport();                                                         // slot 0
    virtual void unk_slot_1();
    virtual bool AddHandler(UserPacketHandler *handler, int port, int stream, int unread);      // slot 2
    virtual bool RemoveHandler(int port, int stream);                                   // slot 3
    virtual void unk_slot_4();
    virtual bool Open(unsigned short port, unsigned short *openedPort, int isServer, int unread);       // slot 5
    virtual void unk_slot_6();
    virtual void unk_slot_7();
    virtual bool Send(unsigned short port, int targetPort, int stream, int unread, PacketOut *packet);  // slot 8
};

// VIEW: what the discovery reads in the root of the transport layer, to be joined with root_transport.h
class TransportRoot {
public:
    static TransportRoot *GetInstance()
    {
        InstanceControl *control = InstanceTable::GetControl(InstanceControl::INDEX_ROOT_TRANSPORT);
        return control != 0 ? (TransportRoot *)control->GetInstance() : 0;
    }

    // GetTransport -- what sends the packets of the current context. The name is invented.
    static PacketTransport *GetTransport() { return GetInstance()->m_pTransport; }

private:
    unsigned int unk_00[13];        // +0x00
    PacketTransport *m_pTransport;  // +0x34
};

// The settings of the discovery in the local network. The names are invented.
extern unsigned short g_discoveryPort;                                                  // 0x111cd808
extern bool g_bFindSessionsInLAN;                                                       // 0x111cd80a

// LANSessionDiscovery.cpp names the class. The members' names are invented.
class LANSessionDiscovery : public SessionDiscovery {
public:
    enum Kind {
        KIND_REQUEST = 1,
        KIND_ANSWER = 2
    };

    LANSessionDiscovery();                                                              // 0x4c3a40
    virtual ~LANSessionDiscovery();                                                     // slot 0: 0x4c3cf0
    virtual const wchar_t *GetName();                                                   // slot 1
    virtual void BeginSearch();                                                         // slot 2: 0x4c3bf0
    virtual void EndSearch();                                                           // slot 3
    virtual void Leave(SessionDescription *description);                                // slot 4
    virtual void Publish(SessionDescription *description);                              // slot 5
    virtual void Update(SessionDescription *description);                               // slot 6
    virtual void Shutdown();                                                            // slot 7
    virtual bool Answer(EndPoint *endPoint, Buffer *packet, StationURL *sender);        // slot 8: 0x4c3d10
    virtual bool IsBehindNAT(unsigned int sessionType);                                 // slot 9

    void Protect(Message *message);                                                     // 0x4c34f0
    bool Unprotect(Message *message);                                                   // 0x4c3530
    Message *CreateMessage(unsigned int kind);                                          // 0x4c3570
    Message *CreateRequest(unsigned int time);                                          // 0x4c35c0
    Message *CreateAnswer(unsigned int time);                                           // 0x4c3610
    void OnAnswer(Message *message);                                                    // 0x4c3680
    LANPacketHandler *OpenHandler();                                                    // 0x4c3720
    void CloseHandler();                                                                // 0x4c3810
    void Send(Message *message, unsigned long host, unsigned short port);               // 0x4c3860
    void Broadcast(Message *message);                                                   // 0x4c3950
    void OnRequest(Message *message);                                                   // 0x4c3970
    bool Dispatch(Message *message);                                                    // 0x4c3ca0

private:
    EncryptionAlgorithm *m_pEncryption;     // +0x10
    ChecksumAlgorithm *m_pChecksum;         // +0x14
    unsigned short m_port;                  // +0x18
    LANPacketHandler *m_pHandler;           // +0x1c
    unsigned int m_requestTime;             // +0x20
};

// VIEW: members of the checksum classes, to be joined with checksum_algorithm.h. The names are invented.
class KeySource : public ChecksumAlgorithm {
public:
    EncryptionKey MakeKey(const char *secret, unsigned int rounds);                     // 0x4c33d0
    static EncryptionKey MakeDefaultKey(const char *secret, unsigned int rounds);       // 0x4c33f0
};

// KeySource::MakeKey -- passes on to the same function of the base. The name is invented.
EncryptionKey KeySource::MakeKey(const char *secret, unsigned int rounds)
{
    return DeriveKey(secret, rounds);
}

// KeySource::MakeDefaultKey -- makes a key out of a secret with MD5. The name is invented.
EncryptionKey KeySource::MakeDefaultKey(const char *secret, unsigned int rounds)
{
    MD5Checksum checksum;
    return ((KeySource &)checksum).MakeKey(secret, rounds);
}

// LANPacketHandler::LANPacketHandler -- works for this discovery. The name is invented.
LANPacketHandler::LANPacketHandler(LANSessionDiscovery *discovery) : m_pDiscovery(discovery)
{
}

// LANPacketHandler::Receive -- hands the content of a packet on with its sender. The name is invented.
bool LANPacketHandler::Receive(int, int, Packet *packet)
{
    StationURL sender;
    ((StationURLParts &)sender).SetInetAddress((InetAddress *)&packet->GetAddress());
    if (m_pDiscovery->Answer(0, packet->GetPayload(), &sender)) {
        packet->ReleaseReference();
        return true;
    }
    return false;
}

// LANSessionDiscovery::Protect -- appends the checksum and encrypts the message. The name is invented.
void LANSessionDiscovery::Protect(Message *message)
{
    m_pChecksum->Append(message->GetBuffer());
    m_pEncryption->Encrypt(message->GetBuffer());
}

// LANSessionDiscovery::Unprotect -- decrypts the message and tests its checksum. The name is invented.
bool LANSessionDiscovery::Unprotect(Message *message)
{
    m_pEncryption->Decrypt(message->GetBuffer());
    return m_pChecksum->Check(message->GetBuffer()) ? true : false;
}

// LANSessionDiscovery::CreateMessage -- a message of this kind, still empty. The name is invented.
Message *LANSessionDiscovery::CreateMessage(unsigned int kind)
{
    Message *message = new (L"LANSessionDiscovery.cpp", 0xbd) Message;
    message->Append(&kind, 1);
    return message;
}

// LANSessionDiscovery::CreateRequest -- a message that asks for sessions. The name is invented.
Message *LANSessionDiscovery::CreateRequest(unsigned int time)
{
    Message *message = CreateMessage(KIND_REQUEST);
    *message << time;
    return message;
}

// LANSessionDiscovery::CreateAnswer -- a message that tells of the own session. The name is invented.
Message *LANSessionDiscovery::CreateAnswer(unsigned int time)
{
    Message *message = CreateMessage(KIND_ANSWER);
    *message << time;
    GetDescription()->Write(*message);
    return message;
}

// LANSessionDiscovery::OnAnswer -- takes the session of another station. The name is invented.
void LANSessionDiscovery::OnAnswer(Message *message)
{
    unsigned int time;
    *message >> time;
    if (time == m_requestTime) {
        SessionDescription description;
        if (description.Read(*message)) {
            StationURL host(description.GetHostUrl());
            description.SetHostUrl(host.GetText());
            description.SetDiscoveryName(GetName());
            Report(description);
        }
    }
}

// LANSessionDiscovery::OpenHandler -- listens to the local network. The name is invented.
LANPacketHandler *LANSessionDiscovery::OpenHandler()
{
    if (!TransportRoot::GetTransport()->Open(m_port, 0, 0, 1)) {
        if (!TransportRoot::GetTransport()->Open(0, &m_port, 0, 1)) {
            return 0;
        }
    }
    m_pHandler = new (L"LANSessionDiscovery.cpp", 0x63) LANPacketHandler(this);
    if (!TransportRoot::GetTransport()->AddHandler(m_pHandler, PacketTransport::PORT_DISCOVERY,
            PacketTransport::STREAM_DISCOVERY, 0)) {
        delete m_pHandler;
        m_pHandler = 0;
    }
    return m_pHandler;
}

// LANSessionDiscovery::CloseHandler -- listens no longer. The name is invented.
void LANSessionDiscovery::CloseHandler()
{
    if (m_pHandler != 0) {
        TransportRoot::GetTransport()->RemoveHandler(PacketTransport::PORT_DISCOVERY,
            PacketTransport::STREAM_DISCOVERY);
        delete m_pHandler;
    }
}

// LANSessionDiscovery::Send -- sends a message outside of any connection. The name is invented.
void LANSessionDiscovery::Send(Message *message, unsigned long host, unsigned short port)
{
    if (m_pHandler != 0) {
        PacketOut *packet = new (L"LANSessionDiscovery.cpp", 0xcc) PacketOut(0, Packet::TYPE_USER, 0,
            message->GetBuffer());
        InetAddress address;
        ((InetAddressParts &)address).SetHost(host);
        ((InetAddressParts &)address).SetPort(port);
        packet->SetAddress(address);
        packet->Trace(0x4000000);
        TransportRoot::GetTransport()->Send(m_port, PacketTransport::PORT_DISCOVERY,
            PacketTransport::STREAM_DISCOVERY, 1, packet);
        packet->ReleaseReference();
    }
}

// LANSessionDiscovery::Broadcast -- sends a message to everybody in the local network. The name is invented.
void LANSessionDiscovery::Broadcast(Message *message)
{
    if (m_pHandler != 0) {
        Send(message, 0xffffffff, g_discoveryPort);
    }
}

// LANSessionDiscovery::OnRequest -- tells somebody of the own session. The name is invented.
void LANSessionDiscovery::OnRequest(Message *message)
{
    if (m_pTable->IsJoinAllowed()) {
        unsigned int time;
        *message >> time;
        Message *answer = CreateAnswer(time);
        StationURL *sender = *(StationURL **)message->GetTarget();
        Protect(answer);
        InetAddress address;
        ((StationURLParts *)sender)->GetInetAddress(&address);
        Send(answer, address.GetHost(), address.GetPort());
        delete (HeapMessage *)answer;
    }
}

// LANSessionDiscovery::LANSessionDiscovery -- listens at once when the program wants it. The name follows from the class.
LANSessionDiscovery::LANSessionDiscovery()
{
    NetworkUse::Start();
    m_pEncryption = new (L"LANSessionDiscovery.cpp", 0x42) RC4Encryption;
    m_pChecksum = new (g_szLANSessionDiscovery2, 0x43) MD5Checksum;
    EncryptionKey key = KeySource::MakeDefaultKey("LAN", 0x1003);
    m_port = g_discoveryPort;
    if (g_bFindSessionsInLAN) {
        m_pHandler = OpenHandler();
    } else {
        m_pHandler = 0;
    }
    m_pEncryption->SetKey(key);
}

// LANSessionDiscovery::~LANSessionDiscovery -- listens no longer. The name follows from the class.
LANSessionDiscovery::~LANSessionDiscovery()
{
    delete m_pEncryption;
    delete m_pChecksum;
    CloseHandler();
    NetworkUse::Stop();
}

// LANSessionDiscovery::BeginSearch -- asks everybody in the local network. The name is invented.
void LANSessionDiscovery::BeginSearch()
{
    m_requestTime = (unsigned int)(unsigned __int64)Clock::GetNow();
    Message *request = CreateRequest(m_requestTime);
    Protect(request);
    Broadcast(request);
    delete (HeapMessage *)request;
}

// LANSessionDiscovery::Dispatch -- takes a message of another station. The name is invented.
bool LANSessionDiscovery::Dispatch(Message *message)
{
    unsigned int kind = 0;
    message->Extract(&kind, 1);
    switch (kind) {
    case KIND_REQUEST:
        OnRequest(message);
        break;
    case KIND_ANSWER:
        OnAnswer(message);
        break;
    }
    return true;
}

// LANSessionDiscovery::Answer -- takes a packet from the local network. The name is invented.
bool LANSessionDiscovery::Answer(EndPoint *, Buffer *packet, StationURL *sender)
{
    Buffer *data = new (L"LANSessionDiscovery.cpp", 0x98) Buffer(0x400);
    *data = *packet;
    Message message(data);
    if (Unprotect(&message)) {
        if (message.IsLengthValid()) {
            message.SetTarget((unsigned int)sender);
            Dispatch(&message);
        } else {
            data->ReleaseReference();
            return false;
        }
    }
    data->ReleaseReference();
    return true;
}

} // namespace Quazal
