// udp_transport_sockets.cpp -- opens and closes the sockets and the virtual ports, from UDPTransport.cpp
#include "udp_transport.h"

// Everything of the library comes from its own heap. transport_counters.h does not say so.
inline void *operator new(size_t size, const wchar_t *file, unsigned int line)
{
    return Quazal::RootObject::operator new(size, file, line);
}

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
    bool RemoveURL(const StationURL &url);                                              // 0x49b520
    void AddURL(const StationURL &url);                                                 // 0x49b9e0
};

// Delays and drops what this station sends. OutputEmulationDevice.cpp names the class.
class OutputEmulationDevice : public EmulationDevice {
public:
    OutputEmulationDevice() {}
    virtual ~OutputEmulationDevice();
};

// A failure that result_class.h does not list. The name is invented.
enum { RESULT_SOCKETS_UNAVAILABLE = 0x8001000c };

// FAKEMATCH: L"UDPTransport.cpp" twice more; the original was built without the merging of equal texts
extern const wchar_t g_szUDPTransport3[];
extern const wchar_t g_szUDPTransport4[];

// UDPTransport::Start -- makes what every transport needs and starts the work. The name is invented.
Result UDPTransport::Start()
{
    if (!IOCompletionNotifier::StartSockets()) {
        return Result((ResultCode)RESULT_SOCKETS_UNAVAILABLE);
    }
    m_pOutput = new (L"UDPTransport.cpp", 0x92) OutputEmulationDevice;
    m_pInput = new (g_szUDPTransport3, 0x93) InputEmulationDevice;
    m_pCounters = new (g_szUDPTransport4, 0x94) TransportCounters;
    StartWork();
    return Result(RESULT_SUCCESS);
}

// UDPTransport::RemoveStream -- frees a virtual port. The name is invented.
bool UDPTransport::RemoveStream(VirtualPort::StreamType streamType, unsigned char port)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    VirtualPort key(streamType, port);
    if (FindStream(key) != 0) {
        m_streams.erase(key);
        return true;
    }
    return false;
}

// UDPTransport::Close -- a user of the port leaves, and the last one closes it. The name is invented.
bool UDPTransport::Close(unsigned short port)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (GetTranslation() != 0) {
        port = GetTranslation()->GetInnerPort(port);
    }
    QueuingSocket *socket = FindSocket(port);
    if (socket != 0) {
        if (socket->GetUseCount() == 1) {
            m_sockets.erase(port);
            socket->Close();
            delete socket;
            if (LocalTransport::GetInstance() != 0) {
                for (unsigned int i = 0; i < GetAddressCount(); ++i) {
                    StationURL url;
                    PortAddress address;
                    address.SetHost(GetAddress(i));
                    address.SetPort(port);
                    url.SetInetAddress(&address);
                    LocalTransport::GetInstance()->RemoveURL(url);
                }
            }
        } else {
            socket->RemoveUse();
        }
        return true;
    }
    return false;
}

// UDPTransport::AddStream -- gives a virtual port to a stream, a free one if the number is 0. The name is invented.
bool UDPTransport::AddStream(TransportStream *stream, VirtualPort::StreamType streamType, unsigned char port,
    unsigned char *usedPort)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    VirtualPort key;
    if (port != 0) {
        key = VirtualPort(streamType, port);
    } else {
        for (port = 15; port > 0; --port) {
            VirtualPort candidate(streamType, port);
            key = candidate;
            if (FindStream(candidate) == 0) {
                break;
            }
        }
        if (port == 0) {
            Log::Printf(LOG_CRITICAL, L"There are no more streams available.  The limit of 16 streams per process has "
                L"been reached");
            return false;
        }
    }
    if (FindStream(key) != 0) {
        return false;
    }
    m_streams[key] = stream;
    if (usedPort != 0) {
        *usedPort = port;
    }
    return true;
}

// UDPTransport::OpenSocket -- a new socket for the port. The name is invented.
bool UDPTransport::OpenSocket(unsigned short port, unsigned short *usedPort, int arg)
{
    QueuingSocket *socket = new (L"UDPTransport.cpp", 0xfb) QueuingSocket(&m_notifier, arg);
    socket->SetMaximumSize(m_maximumPacketSize);
    socket->SetTransport(this);
    if (!socket->Create()) {
        delete socket;
        return false;
    }
    PortAddress address;
    address.SetPort(port);
    if (!socket->Open(&address, usedPort)) {
        socket->Close();
        delete socket;
        *usedPort = 0;
        return false;
    }
    m_sockets[*usedPort] = socket;
    socket->Receive(m_maximumPacketSize);
    return true;
}

} // namespace Quazal
