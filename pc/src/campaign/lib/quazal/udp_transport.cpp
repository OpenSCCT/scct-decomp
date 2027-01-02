// udp_transport.cpp -- makes, opens and ends the UDP transport, from UDPTransport.cpp
#include "udp_transport.h"

namespace Quazal {

// VIEW: part of RootTransport, to be joined with root_transport.h
// Knows the addresses under which this station can be reached. The names of the members are invented.
class LocalTransport : public RootObject {
public:
    static LocalTransport *GetInstance()
    {
        return (LocalTransport *)InstanceTable::GetInstance(InstanceControl::INDEX_ROOT_TRANSPORT);
    }

    CriticalSection &GetLock();                                                         // 0x49b250
    void AddURL(const StationURL &url);                                                 // 0x49b9e0
};

// VIEW: what object_thread.h keeps private, to be joined with ObjectThreadRoot
struct ThreadMembers {
    unsigned int unk_00[5];
    bool m_bLaunched;               // +0x14
};

// HasLaunched -- whether the thread has been started. The name is invented.
inline bool HasLaunched(const ObjectThreadRoot *thread) { return ((const ThreadMembers *)thread)->m_bLaunched; }

// VIEW: the destructor of TransportCounters, to be joined with transport_counters.h
class CountersOnHeap : public RootObject {
public:
    ~CountersOnHeap();                                                                  // 0x4c82a0
};

// UDPTransport::UDPTransport -- has no socket yet. The name follows from the class.
UDPTransport::UDPTransport()
    : m_profile(L"Transport Job", 1000), m_outgoingCount(L"UDP Outgoing Queue Size", 60000),
      m_incomingCount(L"UDP Incoming Queue Size", 60000)
{
    Core::BeginDispatch();
    m_bStopping = false;
    m_pThread = 0;
    m_pJob = 0;
    m_pFirstOutgoing = 0;
    m_pLastOutgoing = 0;
    m_pFirstIncoming = 0;
    m_pLastIncoming = 0;
    m_pOutput = 0;
    m_pInput = 0;
    m_pCounters = 0;
    m_context = Context::GetCurrent();
    m_maximumPacketSize = 1000;
}

// UDPTransport::Open -- opens a port, any port if the number is 0. The name is invented.
bool UDPTransport::Open(unsigned short port, unsigned short *usedPort, bool isPublic, int arg)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    bool isNew = false;
    unsigned short innerPort = port;
    unsigned short openedPort = 0;
    if (GetTranslation() != 0 && port < 10000) {
        innerPort = GetTranslation()->GetInnerPort(port);
    }
    if (port == 0) {
        if (m_sockets.size() != 0 && m_sockets.begin()->second->GetArgument() == arg) {
            innerPort = m_sockets.begin()->first;
        } else if (GetTranslation() != 0) {
            ++innerPort;
            unsigned short end = innerPort + 100;
            while (!Open(innerPort, usedPort, true, 0)) {
                ++innerPort;
                if (innerPort == end) {
                    return false;
                }
            }
            return true;
        }
    }
    if (openedPort == 0) {
        QueuingSocket *socket = FindSocket(innerPort);
        if (socket != 0) {
            socket->AddUse();
            openedPort = socket->GetAddress()->GetPort();
        }
    }
    if (openedPort == 0) {
        if (OpenSocket(innerPort, &openedPort, arg)) {
            if (isPublic) {
                isNew = true;
                for (unsigned int i = 0; i < GetAddressCount(); ++i) {
                    StationURL url;
                    PortAddress address;
                    address.SetHost(GetAddress(i));
                    address.SetPort(openedPort);
                    url.SetInetAddress(&address);
                    ScopedLock urlLock(LocalTransport::GetInstance()->GetLock());
                    LocalTransport::GetInstance()->AddURL(url);
                }
            }
        } else {
            return false;
        }
    }
    if (GetTranslation() != 0) {
        openedPort = GetTranslation()->GetOuterPort(openedPort);
    }
    if (usedPort != 0) {
        *usedPort = openedPort;
    }
    if (isNew) {
        m_port = openedPort;
    }
    return true;
}

// UDPTransport::~UDPTransport -- waits for the thread and closes every port. The name follows from the class.
UDPTransport::~UDPTransport()
{
    m_bStopping = true;
    if (m_pThread != 0 && HasLaunched(m_pThread)) {
        m_pThread->WaitForEnd(ObjectThreadRoot::FOREVER);
        delete m_pThread;
    }
    if (m_pJob != 0 && Scheduler::GetInstance() != 0) {
        Scheduler::GetInstance()->RemovePeriodicJob(m_pJob);
        m_pJob->ReleaseReference();
    }
    while (m_sockets.size() != 0) {
        if (GetTranslation() != 0) {
            RemoveTranslation(GetTranslation());
        }
        Close(m_sockets.begin()->first);
    }
    while (m_streams.size() != 0) {
        VirtualPort port = m_streams.begin()->first;
        Close(port.GetValue());
        m_streams.erase(port);
    }
    while (m_pFirstOutgoing != 0) {
        Packet *next = m_pFirstOutgoing->m_pNext;
        m_pFirstOutgoing->ReleaseReference();
        m_pFirstOutgoing = next;
    }
    while (m_pFirstIncoming != 0) {
        Packet *next = m_pFirstIncoming->m_pNext;
        m_pFirstIncoming->ReleaseReference();
        m_pFirstIncoming = next;
    }
    IOCompletionNotifier::StopSockets();
    delete m_pOutput;
    delete m_pInput;
    delete (CountersOnHeap *)m_pCounters;
    Core::EndDispatch();
}

} // namespace Quazal
